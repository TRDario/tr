/// @file
/// @brief Implements audio_source.hpp.

#include <AL/al.h>
#include <AL/alext.h>
#include <tr/audio/audio_context.hpp>
#include <tr/audio/audio_source.hpp>
#include <tr/audio/audio_stream.hpp>
#include <tr/utility/out_handle.hpp>
#include <tr/utility/variant.hpp>

//

tr::audio_source::audio_source(audio_context& context, int priority) noexcept
	: m_source{al_source_deleter{context}}
	, m_priority{priority}
	, m_class_mask{}
	, m_gain{1.0f}
{
	context.al().generate_sources(context.alc_context(), 1, out_handle{m_source});
}

void tr::audio_source::al_source_deleter::operator()(unsigned int source) const noexcept
{
	context.al().delete_sources(context.alc_context(), 1, &source);
}

//

void tr::audio_source::attach(std::shared_ptr<audio_buffer> buffer)
{
	audio_context& context{m_source.get_deleter().context};
	const std::lock_guard context_mutex_lock{context.lock_mutex()};
	const internal::openal al{context.al()};
	ALCcontext* const alc_context{context.alc_context()};
	const unsigned int source{m_source.get()};

	al.source_stop(alc_context, source);
	al.set_source_property_i(alc_context, source, AL_BUFFER, 0);
	al.set_source_property_i(alc_context, source, AL_LOOPING, false);
	buffer->set_loop_points(start, buffer->length());
	al.set_source_property_i(alc_context, source, AL_BUFFER, buffer->al_buffer());
	al.set_source_property_i(alc_context, source, AL_DIRECT_CHANNELS_SOFT, buffer->channels() == 2);
	m_attachment.emplace<std::shared_ptr<audio_buffer>>(std::move(buffer));
}

void tr::audio_source::attach(std::unique_ptr<audio_stream>&& stream)
{
	audio_context& context{m_source.get_deleter().context};
	const std::lock_guard context_mutex_lock{context.lock_mutex()};
	const internal::openal al{context.al()};
	ALCcontext* const alc_context{context.alc_context()};
	const unsigned int source{m_source.get()};

	al.source_stop(alc_context, source);
	al.set_source_property_i(alc_context, source, AL_BUFFER, 0);
	al.set_source_property_i(alc_context, source, AL_LOOPING, false);
	al.set_source_property_i(alc_context, source, AL_DIRECT_CHANNELS_SOFT, stream->channels() == 2);
	m_attachment.emplace<internal::buffered_audio_stream>(m_source.get_deleter().context, std::move(stream));
}

void tr::audio_source::remove_attachment()
{
	audio_context& context{m_source.get_deleter().context};
	const std::lock_guard context_mutex_lock{context.lock_mutex()};
	const internal::openal al{context.al()};
	ALCcontext* const alc_context{context.alc_context()};
	const unsigned int source{m_source.get()};

	al.source_stop(alc_context, source);
	al.set_source_property_i(alc_context, source, AL_BUFFER, 0);
	al.set_source_property_i(alc_context, source, AL_LOOPING, false);
	m_attachment.reset();
}

//

tr::audio_state tr::audio_source::state() const noexcept
{
	const audio_context& context{m_source.get_deleter().context};

	ALint state;
	context.al().get_source_property_i(context.alc_context(), m_source.get(), AL_SOURCE_STATE, &state);
	switch (state) {
	case AL_INITIAL:
		return audio_state::initial;
	case AL_PLAYING:
		return audio_state::playing;
	case AL_PAUSED:
		return audio_state::paused;
	case AL_STOPPED:
		return audio_state::stopped;
	default:
		return audio_state::initial;
	}
}

void tr::audio_source::play()
{
	audio_context& context{m_source.get_deleter().context};
	const internal::openal al{context.al()};
	ALCcontext* const alc_context{context.alc_context()};
	const unsigned int source{m_source.get()};

	if (const opt_ref<internal::buffered_audio_stream> stream{m_attachment}) {
		const std::lock_guard context_mutex_lock{context.lock_mutex()};
		const audio_state prev_state{state()};
		if (prev_state == audio_state::initial || prev_state == audio_state::stopped) {
			al.set_source_property_i(alc_context, source, AL_BUFFER, 0);
			const inplace_vector<unsigned int, 4> filled_buffers{stream->try_refill_all()};
			if (!filled_buffers.empty()) {
				al.source_queue_buffers(alc_context, source, filled_buffers.size(), filled_buffers.data());
			}
		}
	}
	al.source_play(alc_context, source);
}

void tr::audio_source::pause() noexcept
{
	const audio_context& context{m_source.get_deleter().context};
	context.al().source_pause(context.alc_context(), m_source.get());
}

void tr::audio_source::stop()
{
	audio_context& context{m_source.get_deleter().context};
	context.al().source_stop(context.alc_context(), m_source.get());
	if (const opt_ref<internal::buffered_audio_stream> stream{m_attachment}) {
		const std::lock_guard context_mutex_lock{context.lock_mutex()};
		stream->seek(stream->loop_start());
	}
}

//

void tr::audio_source::set_class_mask(const audio_class_mask& mask) noexcept
{
	m_class_mask = mask;
	set_gain(m_gain);
}

void tr::audio_source::set_pitch(float pitch) noexcept
{
	TR_ASSERT(pitch >= 0.0f, "Tried to set the pitch of an audio source to invalid value '{}'.", pitch);

	const audio_context& context{m_source.get_deleter().context};
	context.al().set_source_property_f(context.alc_context(), m_source.get(), AL_PITCH, pitch);
}

void tr::audio_source::set_gain(float gain) noexcept
{
	TR_ASSERT(gain >= 0.0f, "Tried to set the gain of an audio source to invalid value '{}'.", gain);

	const audio_context& context{m_source.get_deleter().context};

	m_gain = gain;
	for (audio_class_id i{0}; i < audio_class_count; ++i) {
		if (m_class_mask[i]) {
			gain *= context.class_gain(i);
		}
	}
	context.al().set_source_property_f(context.alc_context(), m_source.get(), AL_GAIN, gain);
}

void tr::audio_source::set_max_distance(float distance) noexcept
{
	TR_ASSERT(distance >= 0.0f, "Tried to set audio source max distance to invalid value '{}'.", distance);

	const audio_context& context{m_source.get_deleter().context};
	context.al().set_source_property_f(context.alc_context(), m_source.get(), AL_MAX_DISTANCE, distance);
}

void tr::audio_source::set_rolloff_factor(float rolloff) noexcept
{
	TR_ASSERT(rolloff >= 0.0f, "Tried to set audio source rolloff factor to invalid value '{}'.", rolloff);

	const audio_context& context{m_source.get_deleter().context};
	context.al().set_source_property_f(context.alc_context(), m_source.get(), AL_ROLLOFF_FACTOR, rolloff);
}

void tr::audio_source::set_reference_distance(float distance) noexcept
{
	TR_ASSERT(distance >= 0.0f, "Tried to set audio source reference distance to invalid value '{}'.", distance);

	const audio_context& context{m_source.get_deleter().context};
	context.al().set_source_property_f(context.alc_context(), m_source.get(), AL_REFERENCE_DISTANCE, distance);
}

void tr::audio_source::set_gain_outside_cone(float gain) noexcept
{
	TR_ASSERT(gain >= 0.0f, "Tried to set audio source gain outside cone to invalid value '{}'.", gain);

	const audio_context& context{m_source.get_deleter().context};
	context.al().set_source_property_f(context.alc_context(), m_source.get(), AL_CONE_OUTER_GAIN, gain);
}

void tr::audio_source::set_cone_widths(tr::angle<float> inner, tr::angle<float> outer) noexcept
{
	TR_ASSERT(inner >= 0_deg && inner < 360_deg, "Tried to set audio source inner cone width to invalid value '{:d}'.", inner);
	TR_ASSERT(outer >= 0_deg && outer < 360_deg, "Tried to set audio source outer cone width to invalid value '{:d}'.", outer);
	TR_ASSERT(inner < outer, "Tried to set audio source outer cone as thinner than inner cone (inner: {:d}, outer: {:d}).", inner, outer);

	const audio_context& context{m_source.get_deleter().context};
	const internal::openal al{context.al()};
	ALCcontext* const alc_context{context.alc_context()};
	const unsigned int source{m_source.get()};

	al.set_source_property_f(alc_context, source, AL_CONE_INNER_ANGLE, inner.degs());
	al.set_source_property_f(alc_context, source, AL_CONE_OUTER_ANGLE, outer.degs());
}

void tr::audio_source::set_origin(audio_origin type) noexcept
{
	const audio_context& context{m_source.get_deleter().context};
	context.al().set_source_property_i(context.alc_context(), m_source.get(), AL_SOURCE_RELATIVE, static_cast<ALint>(type));
}

void tr::audio_source::set_position(glm::vec3 position) noexcept
{
	const audio_context& context{m_source.get_deleter().context};
	context.al().set_source_property_fv(context.alc_context(), m_source.get(), AL_POSITION, &position.x);
}

void tr::audio_source::set_velocity(glm::vec3 velocity) noexcept
{
	const audio_context& context{m_source.get_deleter().context};
	context.al().set_source_property_fv(context.alc_context(), m_source.get(), AL_VELOCITY, &velocity.x);
}

void tr::audio_source::set_direction(glm::vec3 direction) noexcept
{
	const audio_context& context{m_source.get_deleter().context};
	context.al().set_source_property_fv(context.alc_context(), m_source.get(), AL_DIRECTION, &direction.x);
}

void tr::audio_source::set_offset(fsecs offset)
{
	audio_context& context{m_source.get_deleter().context};
	const internal::openal& al{context.al()};
	ALCcontext* const alc_context{context.alc_context()};
	const unsigned int source{m_source.get()};

	if (const opt_ref<internal::buffered_audio_stream> stream{m_attachment}) {
		const std::lock_guard context_mutex_lock{m_source.get_deleter().context.lock_mutex()};
		const audio_state prev_state{state()};
		stream->seek(offset);
		al.source_stop(alc_context, source);

		if (prev_state == audio_state::playing || prev_state == audio_state::paused) {
			al.set_source_property_i(alc_context, source, AL_BUFFER, 0);
			const inplace_vector<unsigned int, 4> filled_buffers{stream->try_refill_all()};
			if (!filled_buffers.empty()) {
				al.source_queue_buffers(alc_context, source, filled_buffers.size(), filled_buffers.data());
			}
			al.source_play(alc_context, source);
			if (prev_state == audio_state::paused) {
				al.source_pause(alc_context, source);
			}
		}
	}
	else {
		al.set_source_property_f(alc_context, source, AL_SEC_OFFSET, offset.count());
	}
}

void tr::audio_source::set_looping(bool value)
{
	audio_context& context{m_source.get_deleter().context};

	if (const opt_ref<internal::buffered_audio_stream> stream{m_attachment}) {
		const std::lock_guard context_mutex_lock{context.lock_mutex()};
		stream->set_looping(value);
	}
	else {
		context.al().set_source_property_i(context.alc_context(), m_source.get(), AL_LOOPING, value);
	}
}

void tr::audio_source::set_loop_points(fsecs start_point, fsecs end_point)
{
	audio_context& context{m_source.get_deleter().context};

	const fsecs length{this->length()};
	if (length == start) {
		return;
	}

	start_point = std::clamp(start_point, start, length);
	end_point = std::clamp(end_point, start, length);
	if (start_point > end_point) {
		std::swap(start_point, end_point);
	}

	if (const opt_ref<internal::buffered_audio_stream> stream{m_attachment}) {
		const std::lock_guard context_mutex_lock{context.lock_mutex()};
		stream->set_loop_points(start_point, end_point);
	}
	else if (const opt_ref<std::shared_ptr<audio_buffer>> buffer_ptr{m_attachment}) {
		audio_buffer& buffer{**buffer_ptr};

		const internal::openal& al{context.al()};
		ALCcontext* const alc_context{context.alc_context()};
		const unsigned int source{m_source.get()};

		al.set_source_property_i(alc_context, source, AL_BUFFER, 0);
		buffer.set_loop_points(start_point, end_point);
		al.set_source_property_i(alc_context, source, AL_BUFFER, buffer.al_buffer());
	}
}

//

void tr::audio_source::set_pitch(float end_pitch, fsecs time)
{
	TR_ASSERT(end_pitch >= 0.0f, "Tried to set the pitch of an audio source to invalid value '{}'.", end_pitch);
	TR_ASSERT(time > fsecs::zero(), "Tried to set the pitch of an audio source over an invalid time period of {}.", time);

	m_source.get_deleter().context.create_command(*this, &audio_source::set_pitch, pitch(), end_pitch, time);
}

void tr::audio_source::set_gain(float end_gain, fsecs time)
{
	TR_ASSERT(end_gain >= 0.0f, "Tried to set the gain of an audio source to invalid value '{}'.", end_gain);
	TR_ASSERT(time > fsecs::zero(), "Tried to set the gain of an audio source over an invalid time period of {}.", time);

	m_source.get_deleter().context.create_command(*this, &audio_source::set_gain, m_gain, end_gain, time);
}

void tr::audio_source::set_max_distance(float end_distance, fsecs time)
{
	m_source.get_deleter().context.create_command(*this, &audio_source::set_max_distance, max_distance(), end_distance, time);
}

void tr::audio_source::set_rolloff_factor(float end_rolloff, fsecs time)
{
	m_source.get_deleter().context.create_command(*this, &audio_source::set_rolloff_factor, rolloff_factor(), end_rolloff, time);
}

void tr::audio_source::set_reference_distance(float end_distance, fsecs time)
{
	m_source.get_deleter().context.create_command(*this, &audio_source::set_reference_distance, reference_distance(), end_distance, time);
}

void tr::audio_source::set_gain_outside_cone(float end_gain, fsecs time)
{
	m_source.get_deleter().context.create_command(*this, &audio_source::set_gain_outside_cone, gain_outside_cone(), end_gain, time);
}

void tr::audio_source::set_cone_widths(tr::angle<float> inner, tr::angle<float> outer, fsecs time)
{
	m_source.get_deleter().context.create_command(*this, &audio_source::set_cone_widths, std::tuple{inner_cone_width(), outer_cone_width()},
												  std::tuple{inner, outer}, time);
}

void tr::audio_source::set_position(glm::vec3 end_position, fsecs time)
{
	m_source.get_deleter().context.create_command(*this, &audio_source::set_position, position(), end_position, time);
}

void tr::audio_source::set_velocity(glm::vec3 end_velocity, fsecs time)
{
	m_source.get_deleter().context.create_command(*this, &audio_source::set_velocity, velocity(), end_velocity, time);
}

void tr::audio_source::set_direction(glm::vec3 end_direction, fsecs time)
{
	m_source.get_deleter().context.create_command(*this, &audio_source::set_direction, direction(), end_direction, time);
}

//

tr::audio_context& tr::audio_source::context() const noexcept
{
	return m_source.get_deleter().context;
}

int tr::audio_source::priority() const noexcept
{
	return m_priority;
}

const tr::audio_class_mask& tr::audio_source::class_mask() const noexcept
{
	return m_class_mask;
}

float tr::audio_source::pitch() const noexcept
{
	const audio_context& context{m_source.get_deleter().context};

	float pitch;
	context.al().get_source_property_f(context.alc_context(), m_source.get(), AL_PITCH, &pitch);
	return pitch;
}

float tr::audio_source::gain() const noexcept
{
	return m_gain;
}

float tr::audio_source::max_distance() const noexcept
{
	const audio_context& context{m_source.get_deleter().context};

	float distance;
	context.al().get_source_property_f(context.alc_context(), m_source.get(), AL_MAX_DISTANCE, &distance);
	return distance;
}

float tr::audio_source::rolloff_factor() const noexcept
{
	const audio_context& context{m_source.get_deleter().context};

	float rolloff;
	context.al().get_source_property_f(context.alc_context(), m_source.get(), AL_ROLLOFF_FACTOR, &rolloff);
	return rolloff;
}

float tr::audio_source::reference_distance() const noexcept
{
	const audio_context& context{m_source.get_deleter().context};

	float ref_dist;
	context.al().get_source_property_f(context.alc_context(), m_source.get(), AL_REFERENCE_DISTANCE, &ref_dist);
	return ref_dist;
}

float tr::audio_source::gain_outside_cone() const noexcept
{
	const audio_context& context{m_source.get_deleter().context};

	float out_gain;
	context.al().get_source_property_f(context.alc_context(), m_source.get(), AL_CONE_OUTER_GAIN, &out_gain);
	return out_gain;
}

tr::angle<float> tr::audio_source::inner_cone_width() const noexcept
{
	const audio_context& context{m_source.get_deleter().context};

	float width;
	context.al().get_source_property_f(context.alc_context(), m_source.get(), AL_CONE_INNER_ANGLE, &width);
	return degs(width);
}

tr::angle<float> tr::audio_source::outer_cone_width() const noexcept
{
	const audio_context& context{m_source.get_deleter().context};

	float width;
	context.al().get_source_property_f(context.alc_context(), m_source.get(), AL_CONE_OUTER_ANGLE, &width);
	return degs(width);
}

tr::audio_origin tr::audio_source::origin() const noexcept
{
	const audio_context& context{m_source.get_deleter().context};

	ALint origin;
	context.al().get_source_property_i(context.alc_context(), m_source.get(), AL_SOURCE_RELATIVE, &origin);
	return static_cast<audio_origin>(origin);
}

glm::vec3 tr::audio_source::position() const noexcept
{
	const audio_context& context{m_source.get_deleter().context};

	glm::vec3 position;
	context.al().get_source_property_fv(context.alc_context(), m_source.get(), AL_POSITION, &position.x);
	return position;
}

glm::vec3 tr::audio_source::velocity() const noexcept
{
	const audio_context& context{m_source.get_deleter().context};

	glm::vec3 velocity;
	context.al().get_source_property_fv(context.alc_context(), m_source.get(), AL_VELOCITY, &velocity.x);
	return velocity;
}

glm::vec3 tr::audio_source::direction() const noexcept
{
	const audio_context& context{m_source.get_deleter().context};

	glm::vec3 direction;
	context.al().get_source_property_fv(context.alc_context(), m_source.get(), AL_DIRECTION, &direction.x);
	return direction;
}

tr::fsecs tr::audio_source::length() const
{
	if (const opt_ref<const internal::buffered_audio_stream> stream{m_attachment}) {
		return stream->length();
	}
	else if (const opt_ref<const std::shared_ptr<audio_buffer>> buffer{m_attachment}) {
		return (*buffer)->length();
	}
	else {
		return start;
	}
}

tr::fsecs tr::audio_source::offset() const
{
	const audio_context& context{m_source.get_deleter().context};
	const internal::openal al{context.al()};
	ALCcontext* const alc_context{context.alc_context()};
	const unsigned int source{m_source.get()};

	float offset;
	al.get_source_property_f(alc_context, source, AL_SEC_OFFSET, &offset);

	if (const opt_ref<const internal::buffered_audio_stream> stream{m_attachment}) {
		const audio_state state{this->state()};
		if (state == audio_state::initial || state == audio_state::stopped) {
			return stream->tell();
		}

		int current_buffer_id;
		al.get_source_property_i(alc_context, source, AL_BUFFER, &current_buffer_id);
		return stream->buffer_start_offset(current_buffer_id) + fsecs{offset};
	}
	else {
		return fsecs{offset};
	}
}

bool tr::audio_source::looping() const noexcept
{
	if (const opt_ref<const internal::buffered_audio_stream> stream{m_attachment}) {
		return stream->looping();
	}
	else {
		const audio_context& context{m_source.get_deleter().context};

		ALint looping;
		context.al().get_source_property_i(context.alc_context(), m_source.get(), AL_LOOPING, &looping);
		return looping;
	}
}

tr::fsecs tr::audio_source::loop_start() const
{
	if (const opt_ref<const internal::buffered_audio_stream> stream{m_attachment}) {
		return stream->loop_start();
	}
	else if (const opt_ref<const std::shared_ptr<audio_buffer>> buffer{m_attachment}) {
		return (*buffer)->loop_points().first;
	}
	else {
		return start;
	}
}

tr::fsecs tr::audio_source::loop_end() const
{
	if (const opt_ref<const internal::buffered_audio_stream> stream{m_attachment}) {
		return stream->loop_end();
	}
	else if (const opt_ref<const std::shared_ptr<audio_buffer>> buffer{m_attachment}) {
		return (*buffer)->loop_points().second;
	}
	else {
		return start;
	}
}

unsigned int tr::audio_source::al_source() const noexcept
{
	return m_source.get();
}

//

void tr::audio_source::refill_if_needed()
{
	if (const opt_ref<internal::buffered_audio_stream> stream{m_attachment}) {
		const audio_context& context{m_source.get_deleter().context};
		const internal::openal& al{context.al()};
		ALCcontext* const alc_context{context.alc_context()};
		const unsigned int source{m_source.get()};

		ALint buffer_count;
		al.get_source_property_i(alc_context, source, AL_BUFFERS_PROCESSED, &buffer_count);
		if (buffer_count == 0) {
			return;
		}

		inplace_vector<unsigned int, 4> buffers(buffer_count);
		al.source_unqueue_buffers(alc_context, source, buffer_count, buffers.data());

		const inplace_vector<unsigned int, 4> filled_buffers{stream->try_refill(buffers)};
		if (!filled_buffers.empty()) {
			al.source_queue_buffers(alc_context, source, filled_buffers.size(), filled_buffers.data());
		}
	}
}