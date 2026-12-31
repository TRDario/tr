/// @file
/// @brief Provides a dummy audio stream class used in audio tests.

#pragma once
#include <tr/audio/audio_stream.hpp>

//

/// @brief Dummy audio stream used in audio testing.
class dummy_audio_stream final : public tr::audio_stream
{
  public:
	/// @name Observers
	/// @{

	/// @brief Returns a dummy length for the audio stream.
	/// @return `10s`.
	[[nodiscard]] tr::usize length() const override
	{
		return 441000;
	};

	/// @brief Returns a dummy channel count for the audio stream.
	/// @return `1`.
	[[nodiscard]] int channels() const override
	{
		return 1;
	};

	/// @brief Returns a dummy sample rate for the audio stream.
	/// @return `44100`.
	[[nodiscard]] int sample_rate() const override
	{
		return 44100;
	}

	/// @}
	/// @name Operations
	/// @{

	/// @brief Returns the simulated stream position.
	/// @return Simulated stream position.
	[[nodiscard]] tr::usize tell() const override
	{
		return m_position;
	}

	/// @brief Sets the simulated stream position.
	void seek(tr::usize where) override
	{
		m_position = where;
	}

	/// @}

  private:
	/// @brief Current position within the stream.
	tr::usize m_position{0};

	/// @name Operations
	/// @{

	/// @brief Fills a buffer with INT16_MAX and advances the simulated stream position.
	void raw_read(std::span<tr::i16> buffer) override
	{
		std::ranges::fill(buffer, INT16_MAX);
		m_position += buffer.size();
	}

	/// @}
};