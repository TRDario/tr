/// @file
/// @brief Implements internal/buffered_audio_stream_buffer.hpp.

#include <tr/audio/audio_stream.hpp>
#include <tr/audio/internal/buffered_audio_stream_buffer.hpp>

//

tr::internal::buffered_audio_stream_buffer::buffered_audio_stream_buffer(audio_context& context) noexcept
	: m_buffer{context}
{
}

//

tr::usize tr::internal::buffered_audio_stream_buffer::start_offset() const noexcept
{
	return m_start_offset;
}

unsigned int tr::internal::buffered_audio_stream_buffer::al_buffer() const noexcept
{
	return m_buffer.al_buffer();
}

//

void tr::internal::buffered_audio_stream_buffer::refill_from(audio_stream& source)
{
	const usize start_offset{source.tell()};
	i16 data[16384];
	std::span<const i16> used_data{source.read(data)};
	used_data = used_data.subspan(0, used_data.size() - used_data.size() % 2);

	m_buffer.set(used_data, source.channels() == 2 ? audio_format::stereo16 : audio_format::mono16, source.sample_rate());
	m_start_offset = start_offset;
}