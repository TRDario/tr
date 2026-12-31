/// @file
/// @brief Provides `tr::audio_buffer` and related functionality.

/// @ingroup audio
/// @defgroup audio_buffer Audio buffers
/// @brief Contains `tr::audio_buffer` and related functionality.

#pragma once
#include <tr/utility/chrono.hpp>
#include <tr/utility/unique_handle.hpp>

namespace tr
{
	class audio_context;
}

//

namespace tr
{
	/// @ingroup audio_buffer
	/// @brief Audio data format.
	enum class audio_format
	{
		/// @brief 16-bit mono audio.
		mono16 = 0x1101,

		/// @brief 16-bit stereo audio.
		stereo16 = 0x1103
	};

	/// @ingroup audio
	/// @brief Object managing a buffer on an audio device.
	/// Audio buffers represent a memory allocation on the audio device. Such allocations store 16-bit mono or stereo audio data and are
	/// intended to be attached or streamed to audio sources.
	///
	/// `tr::audio_buffer` objects are not intended to be created and managed directly. Rather, their ownership is shared between the user
	/// and the audio context. The user is free to destroy their shared pointer, but the context may keep the buffer alive past that point
	/// if it is actively attached to an audio source.
	class audio_buffer
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @cond implementation_details
		/// @brief Constructs an empty audio buffer.
		/// @param context Context to create the buffer on.
		[[nodiscard]] explicit audio_buffer(audio_context& context) noexcept;
		/// @endcond

		/// @brief Audio buffers are not copyable.
		audio_buffer(const audio_buffer&) = delete;

		/// @brief Audio buffers are not copyable.
		audio_buffer& operator=(const audio_buffer&) = delete;

		/// @brief Audio buffers are not movable.
		audio_buffer(audio_buffer&&) = delete;

		/// @brief Audio buffers are not movable.
		audio_buffer& operator=(audio_buffer&&) = delete;

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Sets the data of the buffer.
		/// @param data Audio data to set to the buffer.
		/// @param format Format of the audio data.
		/// @param sample_rate Sample rate of the audio data.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set(std::span<const i16> data, audio_format format, int sample_rate);

		/// @cond implementation_details
		/// @brief Sets the loop points of the buffer.
		/// @param start_point Starting loop point timestamp.
		/// @param end_point Ending loop point timestamp.
		void set_loop_points(fsecs start_point, fsecs end_point) noexcept;
		/// @endcond

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a reference to the audio context the buffer is on.
		/// @return Reference to the audio context the buffer is on.
		[[nodiscard]] audio_context& context() const noexcept;

		/// @brief Returns the number of samples stored in the buffer.
		/// @return Number of samples stored in the buffer.
		[[nodiscard]] usize size() const noexcept;

		/// @brief Returns the duration of the audio stored in the buffer.
		/// @return Duration of the audio stored in the buffer.
		[[nodiscard]] fsecs length() const noexcept;

		/// @brief Returns the sample rate of the audio stored in the buffer.
		/// @return Sample rate of the audio stored in the buffer.
		[[nodiscard]] int sample_rate() const noexcept;

		/// @brief Returns the number of channels of the audio stored in the buffer.
		/// @return Number of channels of the audio stored in the buffer.
		[[nodiscard]] int channels() const noexcept;

		/// @cond implementation_details
		/// @brief Returns the loop points of the buffer.
		/// @return Pair containing the start and end points of the buffer.
		[[nodiscard]] std::pair<fsecs, fsecs> loop_points() const noexcept;
		/// @endcond

		/// @cond al_interop
		/// @brief Returns a handle to the underlying OpenAL buffer object.
		/// @return Handle to the underlying OpenAL buffer object.
		[[nodiscard]] unsigned int al_buffer() const noexcept;
		/// @endcond

		/// @}

	  private:
		/// @brief OpenAL buffer object deleter.
		struct al_buffer_deleter
		{
			/// @brief Reference to the audio context the buffer is on.
			audio_context& context;

			/// @name Operations
			/// @{

			/// @brief Deletes an OpenAL buffer object.
			/// @param buffer OpenAL buffer object handle.
			void operator()(unsigned int buffer) const noexcept;

			/// @}
		};

		//

		/// @brief Managed handle to an OpenAL buffer object.
		unique_handle<unsigned int, 0, al_buffer_deleter> m_buffer;
	};

	//

	/// @ingroup audio_buffer
	/// @brief Constructs an audio buffer with initial data.
	/// @param context Audio context to create the buffer on.
	/// @param data Data to create the buffer with.
	/// @param format Format of the audio data.
	/// @param sample_rate Sample rate of the audio data.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return Shared pointer to a newly constructed audio buffer.
	[[nodiscard]] std::shared_ptr<audio_buffer> create_audio_buffer(audio_context& context, std::span<const i16> data, audio_format format,
																	int sample_rate);

	/// @ingroup audio_buffer
	/// @brief Loads audio data from file into a new audio buffer.
	/// @param context Audio context to create the buffer on.
	/// @param path Path to the audio file. open_audio_file is used to open the files.
	/// @exception audio_file_open_error If loading the audio file failed.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return Shared pointer to a newly constructed audio buffer.
	[[nodiscard]] std::shared_ptr<audio_buffer> load_audio_file(audio_context& context, const std::filesystem::path& path);
} // namespace tr