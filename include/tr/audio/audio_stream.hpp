/// @file
/// @brief Provides the `tr::audio_stream` interface and related functionality.

/// @ingroup audio
/// @defgroup audio_stream Audio streams
/// @brief Contains the `tr::audio_stream` interface and related functionality.

#pragma once
#include <tr/utility/exception.hpp>

//

namespace tr
{
	/// @ingroup audio_stream
	/// @brief Error thrown when opening an audio file failed.
	class audio_file_open_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an audio file opening error.
		/// @param description Description of the error.
		[[nodiscard]] audio_file_open_error(std::string&& description) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return "Audio file opening error".
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Description of the error.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Always empty.
		[[nodiscard]] std::string_view details() const noexcept override;

		/// @}

	  private:
		/// @brief Description of the error.
		std::string m_description;
	};

	//

	/// @ingroup audio_stream
	/// @brief Interface for a 16-bit mono or stereo audio stream.
	class audio_stream
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Initializes an audio stream.
		[[nodiscard]] audio_stream() noexcept;

		/// @brief Destroys the audio stream.
		virtual ~audio_stream() noexcept = default;

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Sets whether the stream is looping.
		/// @param looping `true` if the stream should loop, `false` otherwise.
		/// @exceptionsafety
		/// This function only throws if the specialization of seek() or tell() throws.
		///
		/// If an exception is thrown and the specialized methods provide a strong exception guarantee, this function has no effect (strong
		/// exception guarantee).
		void set_looping(bool looping);

		/// @brief Sets the loop start of the stream.
		/// @param loop_start Starting loop frame of the stream (will be clamped between `0` and `loop_end() - 1`).
		/// @exceptionsafety
		/// This function only throws if the specialization of length() throws.
		///
		/// If an exception is thrown and the specialized method provides a strong exception guarantee, this function has no effect (strong
		/// exception guarantee).
		void set_loop_start(usize loop_start);

		/// @brief Sets the loop end of the stream.
		/// @param loop_end Ending loop frame of the stream (will be clamped between `loop_start() + 1` and the length of the stream).
		/// This function only throws if the specialization of seek(), tell(), or length() throws.
		///
		/// If an exception is thrown and the specialized methods provide a strong exception guarantee, this function has no effect (strong
		/// exception guarantee).
		void set_loop_end(usize loop_end);

		/// @}
		/// @name Observers
		/// @{

		/// @}

		/// @name Observers
		/// @{

		/// @brief Returns the length of the stream.
		/// @return Number of frames in the stream.
		[[nodiscard]] virtual usize length() const = 0;

		/// @brief Returns the number of channels in the stream.
		/// @return Number of audio channels in the stream.
		[[nodiscard]] virtual int channels() const = 0;

		/// Gets the sample rate of the stream.
		/// @return Sample rate of the stream.
		[[nodiscard]] virtual int sample_rate() const = 0;

		/// @brief Checks whether the stream is looping.
		/// @return `true` if the stream is looping, `false` otherwise.
		[[nodiscard]] bool looping() const noexcept;

		/// @brief Returns the loop start of the stream.
		/// @return Starting loop frame of the stream.
		[[nodiscard]] usize loop_start() const noexcept;

		/// @brief Returns the loop end of the stream.
		/// @exceptionsafety
		/// This function only throws if the specialization of length() throws.
		///
		/// If an exception is thrown and the specialized method provides a strong exception guarantee, this function has no effect (strong
		/// exception guarantee).
		/// @return Ending loop frame of the stream.
		[[nodiscard]] usize loop_end() const;

		/// @}
		/// @name Operations
		/// @{

		/// @brief Returns the current offset within the stream.
		/// @return Offset frames within the stream.
		[[nodiscard]] virtual usize tell() const = 0;

		/// @brief Seeks to an offset relative to the beginning.
		/// @param where Offset frames within the stream.
		virtual void seek(usize where) = 0;

		/// @brief Reads from the stream and returns the span of the buffer that was written to.
		/// @param buffer Buffer to read to.
		/// @exceptionsafety
		/// This function only throws if the specialization of length() throws.
		///
		/// If an exception is thrown and the specialized method provides a basic exception guarantee, `*this` is left in a valid, but
		/// unspecified state (basic exception guarantee).
		/// @return Written-to span of the buffer.
		std::span<i16> read(std::span<i16> buffer);

		/// @}

	  protected:
		/// @name Sentinels
		/// @{

		/// @brief Sentinel representing an unknown ending loop point.
		static constexpr usize unknown_loop_point{std::numeric_limits<usize>::max()};

		/// @}
		/// @name Operations
		/// @{

		/// @brief Reads samples to a destination buffer.
		/// @param buffer Buffer to read to.
		virtual void raw_read(std::span<i16> buffer) = 0;

		/// @}

	  private:
		/// @brief Whether the stream is looping.
		bool m_looping;

		/// @brief Loop starting frame offset.
		usize m_loop_start;

		/// @brief Loop ending frame offset.
		mutable usize m_loop_end;
	};

	//

	/// @ingroup audio_stream
	/// @brief Opens an audio stream from a file.
	/// @details
	/// Currently, only Ogg files are supported.
	///
	/// Ogg files may have embedded loop point metadata which is automatically detected and set by the opening function:
	///
	///  - LOOPSTART=[FRAME] sets the starting loop point and enables looping.
	///
	///  - LOOPEND=[FRAME] sets the ending loop point and enables looping.
	///
	///  - LOOP enables looping.
	/// @param path Path to the audio file.
	/// @exception audio_file_open_error If opening the file failed.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return Audio file stream.
	[[nodiscard]] std::unique_ptr<audio_stream> open_audio_file(const std::filesystem::path& path);
} // namespace tr