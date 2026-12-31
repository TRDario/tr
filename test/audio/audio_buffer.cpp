/// @file
/// @brief Tests audio/audio_buffer.hpp.

#include <gtest/gtest.h>
#include <tr/audio/audio_buffer.hpp>
#include <tr/audio/audio_context.hpp>
#include <tr/audio/audio_device.hpp>

using namespace std::chrono_literals;

//

/// @brief Fixture used to test audio buffers.
class AudioBufferTest : public testing::Test
{
  protected:
	/// @brief Device the buffer's context is created on.
	tr::audio_device device;

	/// @brief Context the buffer is created on.
	tr::audio_context context;

	/// @brief Audio buffer being tested.
	std::shared_ptr<tr::audio_buffer> buffer;

	//

	/// @brief Constructs the fixture.
	AudioBufferTest()
		: device{}
		, context{device}
		, buffer{context.create_audio_buffer()}
	{
	}
};

//

/// @brief Tests whether an audio buffer returns its context.
TEST_F(AudioBufferTest, GetsContext)
{
	EXPECT_EQ(&context, &buffer->context());
}

/// @brief Tests whether mono audio can be set on an audio buffer.
TEST_F(AudioBufferTest, SetsMonoAudio)
{
	constexpr std::array<tr::i16, 44100> data{};

	buffer->set(data, tr::audio_format::mono16, 44100);
	EXPECT_EQ(buffer->size(), 44100);
	EXPECT_EQ(buffer->length(), 1.0s);
	EXPECT_EQ(buffer->sample_rate(), 44100);
	EXPECT_EQ(buffer->channels(), 1);
}

/// @brief Tests whether stereo audio can be set on an audio buffer.
TEST_F(AudioBufferTest, SetsStereoAudio)
{
	constexpr std::array<tr::i16, 88200> data{};

	buffer->set(data, tr::audio_format::stereo16, 44100);
	EXPECT_EQ(buffer->size(), 88200);
	EXPECT_EQ(buffer->length(), 1.0s);
	EXPECT_EQ(buffer->sample_rate(), 44100);
	EXPECT_EQ(buffer->channels(), 2);
}

/// @brief Tests whether a preset audio buffer can be created.
TEST_F(AudioBufferTest, CreatesSetAudioBuffer)
{
	constexpr std::array<tr::i16, 44100> data{};

	const std::shared_ptr<tr::audio_buffer> buffer{tr::create_audio_buffer(context, data, tr::audio_format::mono16, 44100)};
	EXPECT_EQ(buffer->size(), 44100);
	EXPECT_EQ(buffer->length(), 1.0s);
	EXPECT_EQ(buffer->sample_rate(), 44100);
	EXPECT_EQ(buffer->channels(), 1);
}