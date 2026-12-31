/// @file
/// @brief Provides `tr::internal::buffered_audio_stream_buffer`.

#pragma once
#include <tr/audio/audio_buffer.hpp>

namespace tr
{
	class audio_stream;
} // namespace tr

//

namespace tr::internal
{
	/// @ingroup audio_source
	/// @brief Audio buffer used by a buffered audio stream.
	class buffered_audio_stream_buffer
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an audio buffer.
		/// @param context Audio context to create the buffer on.
		[[nodiscard]] buffered_audio_stream_buffer(audio_context& context) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the starting offset of the audio data within the stream.
		/// @return Starting offset of the audio data within the stream.
		[[nodiscard]] usize start_offset() const noexcept;

		/// @cond al_interop
		/// @brief Returns a handle to the underlying OpenAL buffer object.
		/// @return Handle to the underlying OpenAL buffer object.
		[[nodiscard]] unsigned int al_buffer() const noexcept;
		/// @endcond

		/// @}
		/// @name Operations
		/// @{

		/// @brief Refills the buffer with stream data.
		/// @param source Stream to read the data from.
		/// @exceptionsafety If an exception is thrown and the underlying stream's `%tell()`, `read()`, `channels()`, and `sample_rate()`
		/// methods provide at least a basic exception guarantee, this function also provides a basic exception guarantee.
		void refill_from(audio_stream& source);

		/// @}

	  private:
		/// @brief Base audio buffer.
		audio_buffer m_buffer;

		/// @brief Starting offset of the audio data within the stream.
		usize m_start_offset{0};
	};
} // namespace tr::internal