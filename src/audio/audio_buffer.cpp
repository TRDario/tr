/// @file
/// @brief Implements audio_buffer.hpp.

#include <AL/al.h>
#include <AL/alext.h>
#include <tr/audio/audio_buffer.hpp>
#include <tr/audio/audio_context.hpp>
#include <tr/audio/audio_stream.hpp>
#include <tr/utility/exception.hpp>
#include <tr/utility/out_handle.hpp>

//

tr::audio_buffer::audio_buffer(audio_context& context) noexcept
	: m_buffer{al_buffer_deleter{context}}
{
	context.al().generate_buffers(context.alc_context(), 1, out_handle{m_buffer});
}

void tr::audio_buffer::al_buffer_deleter::operator()(unsigned int buffer) const noexcept
{
	context.al().delete_buffers(context.alc_context(), 1, &buffer);
}

//

void tr::audio_buffer::set(std::span<const i16> data, audio_format format, int sample_rate)
{
	const audio_context& context{m_buffer.get_deleter().context};
	const internal::openal& al{context.al()};
	ALCcontext* const alc_context{context.alc_context()};

	const ALsizei data_size{static_cast<ALsizei>(data.size_bytes() - data.size_bytes() % 4)};
	al.set_buffer_data(alc_context, m_buffer.get(), static_cast<ALenum>(format), data.data(), data_size, sample_rate);
	if (al.get_error(alc_context) == AL_OUT_OF_MEMORY) {
		throw out_of_memory{"audio buffer allocation"};
	}
}

void tr::audio_buffer::set_loop_points(fsecs start_point, fsecs end_point) noexcept
{
	const audio_context& context{m_buffer.get_deleter().context};
	const internal::openal& al{context.al()};
	ALCcontext* const alc_context{context.alc_context()};
	const ALuint buffer{m_buffer.get()};

	ALint sample_rate;
	ALint channels;
	al.get_buffer_property_i(alc_context, buffer, AL_FREQUENCY, &sample_rate);
	al.get_buffer_property_i(alc_context, buffer, AL_CHANNELS, &channels);

	const ALint loop_points[2]{round_cast<ALint>(start_point.count() * sample_rate * channels),
							   round_cast<ALint>(end_point.count() * sample_rate * channels)};
	al.set_buffer_property_iv(alc_context, buffer, AL_LOOP_POINTS_SOFT, loop_points);
}

//

tr::audio_context& tr::audio_buffer::context() const noexcept
{
	return m_buffer.get_deleter().context;
}

tr::usize tr::audio_buffer::size() const noexcept
{
	const audio_context& context{this->context()};

	ALint size;
	context.al().get_buffer_property_i(context.alc_context(), m_buffer.get(), AL_SIZE, &size);

	return size / sizeof(i16);
}

tr::fsecs tr::audio_buffer::length() const noexcept
{
	const audio_context& context{m_buffer.get_deleter().context};
	const internal::openal& al{context.al()};
	ALCcontext* const alc_context{context.alc_context()};
	const ALuint buffer{m_buffer.get()};

	ALint size;
	ALint sample_rate;
	ALint channels;
	al.get_buffer_property_i(alc_context, buffer, AL_SIZE, &size);
	al.get_buffer_property_i(alc_context, buffer, AL_FREQUENCY, &sample_rate);
	al.get_buffer_property_i(alc_context, buffer, AL_CHANNELS, &channels);
	size /= sizeof(i16);

	return sample_rate == 0 ? fsecs::zero() : fsecs{static_cast<double>(size) / sample_rate / channels};
}

int tr::audio_buffer::sample_rate() const noexcept
{
	const audio_context& context{m_buffer.get_deleter().context};

	ALint sample_rate;
	context.al().get_buffer_property_i(context.alc_context(), m_buffer.get(), AL_FREQUENCY, &sample_rate);

	return sample_rate;
}

int tr::audio_buffer::channels() const noexcept
{
	const audio_context& context{m_buffer.get_deleter().context};

	ALint channels;
	context.al().get_buffer_property_i(context.alc_context(), m_buffer.get(), AL_CHANNELS, &channels);

	return channels;
}

std::pair<tr::fsecs, tr::fsecs> tr::audio_buffer::loop_points() const noexcept
{
	const audio_context& context{m_buffer.get_deleter().context};
	const internal::openal& al{context.al()};
	ALCcontext* const alc_context{context.alc_context()};
	const ALuint buffer{m_buffer.get()};

	ALint sample_rate;
	ALint channels;
	ALint loop_points[2];
	al.get_buffer_property_i(alc_context, buffer, AL_FREQUENCY, &sample_rate);
	al.get_buffer_property_i(alc_context, buffer, AL_CHANNELS, &channels);
	al.get_buffer_property_iv(alc_context, buffer, AL_LOOP_POINTS_SOFT, loop_points);

	const float samples_per_second{static_cast<float>(sample_rate * channels)};
	return std::pair{fsecs{loop_points[0] / samples_per_second}, fsecs{loop_points[1] / samples_per_second}};
}

unsigned int tr::audio_buffer::al_buffer() const noexcept
{
	return m_buffer.get();
}

//

std::shared_ptr<tr::audio_buffer> tr::create_audio_buffer(audio_context& context, std::span<const i16> data, audio_format format,
														  int sample_rate)
{
	std::shared_ptr<tr::audio_buffer> buffer{context.create_audio_buffer()};
	buffer->set(data, format, sample_rate);
	return buffer;
}

std::shared_ptr<tr::audio_buffer> tr::load_audio_file(audio_context& context, const std::filesystem::path& path)
{
	std::unique_ptr<audio_stream> file{open_audio_file(path)};
	std::vector<i16> data(file->length() * file->channels());
	file->read(data);
	return create_audio_buffer(context, data, file->channels() == 2 ? audio_format::stereo16 : audio_format::mono16, file->sample_rate());
}