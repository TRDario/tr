/// @file
/// @brief Tests audio/audio_stream.hpp.

#include "dummy_audio_stream.hpp"
#include <gtest/gtest.h>

//

/// @brief Test fixture used to test audio streams.
class AudioStreamTest : public testing::Test
{
  protected:
	/// @brief Audio stream being tested.
	std::unique_ptr<tr::audio_stream> stream{std::make_unique<dummy_audio_stream>()};
};

//

/// @brief Tests whether a stream's looping state can be set and gotten.
TEST_F(AudioStreamTest, SetsAndGetsLooping)
{
	EXPECT_EQ(stream->looping(), false);

	stream->set_looping(true);
	EXPECT_EQ(stream->looping(), true);

	stream->set_looping(false);
	EXPECT_EQ(stream->looping(), false);
}

/// @brief Tests whether a stream's loop start can be set and gotten.
TEST_F(AudioStreamTest, SetsAndGetsLoopStart)
{
	EXPECT_EQ(stream->loop_start(), 0);

	stream->set_loop_start(22050);
	EXPECT_EQ(stream->loop_start(), 22050);

	stream->set_loop_end(23000);
	stream->set_loop_start(23050);
	EXPECT_EQ(stream->loop_start(), 22999);
}

/// @brief Tests whether a stream's loop end can be set and gotten.
TEST_F(AudioStreamTest, SetsAndGetsLoopEnd)
{
	EXPECT_EQ(stream->loop_end(), stream->length());

	stream->set_loop_end(22050);
	EXPECT_EQ(stream->loop_end(), 22050);

	stream->set_loop_start(15000);
	stream->set_loop_end(14000);
	EXPECT_EQ(stream->loop_end(), 15001);
}

/// @brief Tests whether a stream reads to a buffer.
TEST_F(AudioStreamTest, Reads)
{
	std::array<tr::i16, 4096> buffer;
	const std::span<tr::i16> read_span{stream->read(buffer)};
	EXPECT_EQ(read_span.size(), 4096);
	EXPECT_EQ(stream->tell(), 4096);
	EXPECT_TRUE(std::ranges::all_of(buffer, [](tr::i16 value) { return value == INT16_MAX; }));
}