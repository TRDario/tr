/// @file
/// @brief Implements internal/buffered_audio_stream.hpp.

#include <tr/audio/audio_stream.hpp>
#include <tr/audio/internal/buffered_audio_stream.hpp>

//

tr::internal::buffered_audio_stream::buffered_audio_stream(audio_context& context, std::unique_ptr<audio_stream>&& stream) noexcept
	: m_stream{std::move(stream)}
	, m_buffers{
		  buffered_audio_stream_buffer{context},
		  buffered_audio_stream_buffer{context},
		  buffered_audio_stream_buffer{context},
		  buffered_audio_stream_buffer{context},
	  }
{
}

//

void tr::internal::buffered_audio_stream::set_looping(bool looping)
{
	m_stream->set_looping(looping);
}

void tr::internal::buffered_audio_stream::set_loop_points(fsecs start_point, fsecs end_point)
{
	const int sample_rate{m_stream->sample_rate()};
	usize begin_sample{static_cast<usize>(start_point.count() * sample_rate)};
	usize end_sample{static_cast<usize>(end_point.count() * sample_rate)};
	if (begin_sample > end_sample) {
		std::swap(begin_sample, end_sample);
	}
	m_stream->set_loop_start(begin_sample);
	m_stream->set_loop_end(end_sample);
}

//

tr::fsecs tr::internal::buffered_audio_stream::length() const
{
	return fsecs{static_cast<float>(m_stream->length()) / m_stream->sample_rate()};
}

bool tr::internal::buffered_audio_stream::looping() const noexcept
{
	return m_stream->looping();
}

tr::fsecs tr::internal::buffered_audio_stream::loop_start() const
{
	return fsecs{static_cast<float>(m_stream->loop_start()) / m_stream->sample_rate()};
}

tr::fsecs tr::internal::buffered_audio_stream::loop_end() const
{
	return fsecs{static_cast<float>(m_stream->loop_end()) / m_stream->sample_rate()};
}

tr::fsecs tr::internal::buffered_audio_stream::buffer_start_offset(unsigned int id) const
{
	const auto buffer_it{std::ranges::find(m_buffers, id, &buffered_audio_stream_buffer::al_buffer)};
	const usize raw_offset{buffer_it->start_offset()};
	return fsecs{static_cast<float>(raw_offset) / m_stream->sample_rate()};
}

//

tr::fsecs tr::internal::buffered_audio_stream::tell() const
{
	return fsecs{static_cast<float>(m_stream->tell()) / m_stream->sample_rate()};
}

void tr::internal::buffered_audio_stream::seek(fsecs where)
{
	m_stream->seek(static_cast<usize>(where.count() * m_stream->sample_rate()));
}

tr::inplace_vector<unsigned int, 4> tr::internal::buffered_audio_stream::try_refill_all()
{
	return try_refill(inplace_vector<unsigned int, 4>{std::views::transform(m_buffers, &buffered_audio_stream_buffer::al_buffer)});
}

tr::inplace_vector<unsigned int, 4> tr::internal::buffered_audio_stream::try_refill(inplace_vector<unsigned int, 4> buffers)
{
	for (int i = 0; i < buffers.size(); ++i) {
		if (!m_stream->looping() && m_stream->tell() == m_stream->length()) {
			buffers.resize(i);
			break;
		}
		std::ranges::find(m_buffers, buffers[i], &buffered_audio_stream_buffer::al_buffer)->refill_from(*m_stream);
	}
	return buffers;
}