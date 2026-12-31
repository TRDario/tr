/// @file
/// @brief Provides `tr::internal::buffered_audio_stream`.

#pragma once
#include <tr/audio/internal/buffered_audio_stream_buffer.hpp>
#include <tr/utility/chrono.hpp>
#include <tr/utility/inplace_vector.hpp>

//

namespace tr::internal
{
	/// @ingroup audio_source
	/// @brief Audio stream with attached audio buffers.
	class buffered_audio_stream
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a buffered audio stream.
		/// @param context Audio context to create the stream on.
		/// @param stream Audio stream to wrap.
		[[nodiscard]] buffered_audio_stream(audio_context& context, std::unique_ptr<audio_stream>&& stream) noexcept;

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Sets whether the stream is looping.
		/// @param looping `true` if the stream should loop, `false` otherwise.
		/// @exceptionsafety Same exception guarantee as the underlying stream's `%set_looping()`.
		void set_looping(bool looping);

		/// @brief Sets the loop points of the stream.
		/// @param start_point Starting loop timestamp of the stream.
		/// @param end_point Ending loop timestamp of the stream.
		/// @exceptionsafety If an exception is thrown and the underlying stream's `set_loop_start()` and `set_loop_end()` provide at least
		/// a basic exception guarantee, this function also provides a basic exception guarantee.
		void set_loop_points(fsecs start_point, fsecs end_point);

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the length of the stream.
		/// @exceptionsafety The weaker exception guarantee of the underlying stream's `%length()` and `sample_rate()` methods.
		/// @return Length of the stream in seconds.
		[[nodiscard]] fsecs length() const;

		/// @brief Checks whether the stream is looping.
		/// @return `true` if the stream is looping, `false` otherwise.
		[[nodiscard]] bool looping() const noexcept;

		/// @brief Returns the loop start timestamp of the stream.
		/// @exceptionsafety The weaker exception guarantee of the underlying stream's `%loop_start()` and `sample_rate()` methods.
		/// @return Starting loop timestamp of the stream.
		[[nodiscard]] fsecs loop_start() const;

		/// @brief Returns the loop end timestamp of the stream.
		/// @exceptionsafety The weaker exception guarantee of the underlying stream's `%loop_end()` and `sample_rate()` methods.
		/// @return Ending loop timestamp of the stream.
		[[nodiscard]] fsecs loop_end() const;

		/// @brief Returns the start offset of a buffer belonging to the stream.
		/// @param id ID of a buffer belonging to the stream.
		/// @exceptionsafety Same exception guarantee as the underlying stream's `sample_rate()`.
		/// @return Starting offset of buffer `id`.
		[[nodiscard]] fsecs buffer_start_offset(unsigned int id) const;

		/// @}
		/// @name Operations
		/// @{

		/// @brief Returns the current offset within the stream.
		/// @exceptionsafety The weaker exception guarantee of the underlying stream's `%tell()` and `sample_rate()` methods.
		/// @return Offset sample within the stream.
		[[nodiscard]] fsecs tell() const;

		/// @brief Seeks to an offset relative to the beginning.
		/// @exceptionsafety The weaker exception guarantee of the underlying stream's `%seek()` and `sample_rate()` methods.
		/// @param where Offset sample within the stream.
		void seek(fsecs where);

		/// @brief Tries to refill all buffers.
		/// @exceptionsafety If an exception is thrown and the underlying stream's `%looping()`, `%tell()`, and `%length()` methods provide
		/// at least a basic exception guarantee, this function also provides a basic exception guarantee.
		/// @return List of buffers that can be requeued.
		[[nodiscard]] inplace_vector<unsigned int, 4> try_refill_all();

		/// @brief Tries to refill buffers.
		/// @param buffers List of buffers to try to refill.
		/// @exceptionsafety If an exception is thrown and the underlying stream's `%looping()`, `%tell()`, `read()`, `channels()`,
		/// `sample_rate()`, and `%length()` methods provide at least a basic exception guarantee, this function also provides a basic
		/// exception guarantee.
		/// @return List of buffers that can be requeued.
		[[nodiscard]] inplace_vector<unsigned int, 4> try_refill(inplace_vector<unsigned int, 4> buffers);

		/// @}

	  private:
		/// @brief Base audio stream.
		std::unique_ptr<audio_stream> m_stream;

		/// @brief Buffers associated with the stream.
		std::array<buffered_audio_stream_buffer, 4> m_buffers;
	};
} // namespace tr::internal