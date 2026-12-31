/// @file
/// @brief Tests audio/audio_source.hpp.

#include "dummy_audio_stream.hpp"
#include <gtest/gtest.h>
#include <tr/audio/audio_context.hpp>
#include <tr/audio/audio_device.hpp>
#include <tr/audio/audio_source.hpp>

using namespace std::chrono_literals;
using namespace tr::angle_literals;

//

namespace
{
	/// @brief Mock audio buffer data.
	constexpr std::array<tr::i16, 44100> buffer_data{};
} // namespace

//

/// @brief Test fixture used to test audio sources.
class AudioSourceTest : public testing::Test
{
  protected:
	/// @brief Device the source's context is created on.
	tr::audio_device device;

	/// @brief Context the source is created on.
	tr::audio_context context;

	/// @brief Audio buffer used in the source testing.
	std::shared_ptr<tr::audio_buffer> buffer;

	/// @brief Audio stream used in the source testing.
	std::unique_ptr<tr::audio_stream> stream;

	/// @brief Audio source being tested.
	std::shared_ptr<tr::audio_source> source;

	//

	/// @brief Constructs the fixture.
	AudioSourceTest()
		: device{}
		, context{device}
		, buffer{tr::create_audio_buffer(context, buffer_data, tr::audio_format::mono16, 44100)}
		, stream{std::make_unique<dummy_audio_stream>()}
		, source{context.create_audio_source(0)}
	{
	}
};

//

/// @brief Tests whether an audio source returns its context.
TEST_F(AudioSourceTest, GetsContext)
{
	EXPECT_EQ(&context, &source->context());
}

/// @brief Tests whether an audio source returns its priority.
TEST_F(AudioSourceTest, GetsPriority)
{
	EXPECT_EQ(source->priority(), 0);
}

/// @brief Tests whether the class mask of an audio source can be set and gotten.
TEST_F(AudioSourceTest, SetsAndGetsClassMask)
{
	source->set_class_mask(0x00000080);
	EXPECT_EQ(source->class_mask(), 0x00000080);
}

/// @brief Tests whether the pitch of an audio source can be set and gotten.
TEST_F(AudioSourceTest, SetsAndGetsPitch)
{
	source->set_pitch(1.5f);
	EXPECT_EQ(source->pitch(), 1.5f);

	source->set_pitch(0.5f, 0.1s);
	std::this_thread::sleep_for(0.2s);
	EXPECT_EQ(source->pitch(), 0.5f);
}

/// @brief Tests whether the gain of an audio source can be set and gotten.
TEST_F(AudioSourceTest, SetsAndGetsGain)
{
	source->set_gain(1.5f);
	EXPECT_EQ(source->gain(), 1.5f);

	source->set_gain(0.5f, 0.1s);
	std::this_thread::sleep_for(0.2s);
	EXPECT_EQ(source->gain(), 0.5f);
}

/// @brief Tests whether the max distance of an audio source can be set and gotten.
TEST_F(AudioSourceTest, SetsAndGetsMaxDistance)
{
	source->set_max_distance(1000.0f);
	EXPECT_EQ(source->max_distance(), 1000.0f);

	source->set_max_distance(100.0f, 0.1s);
	std::this_thread::sleep_for(0.2s);
	EXPECT_EQ(source->max_distance(), 100.0f);
}

/// @brief Tests whether the rolloff factor of an audio source can be set and gotten.
TEST_F(AudioSourceTest, SetsAndGetsRolloffFactor)
{
	source->set_rolloff_factor(2.0f);
	EXPECT_EQ(source->rolloff_factor(), 2.0f);

	source->set_rolloff_factor(0.5f, 0.1s);
	std::this_thread::sleep_for(0.2s);
	EXPECT_EQ(source->rolloff_factor(), 0.5f);
}

/// @brief Tests whether the reference distance of an audio source can be set and gotten.
TEST_F(AudioSourceTest, SetsAndGetsReferenceDistance)
{
	source->set_reference_distance(1000.0f);
	EXPECT_EQ(source->reference_distance(), 1000.0f);

	source->set_reference_distance(100.0f, 0.1s);
	std::this_thread::sleep_for(0.2s);
	EXPECT_EQ(source->reference_distance(), 100.0f);
}

/// @brief Tests whether the gain outside the cone of an audio source can be set and gotten.
TEST_F(AudioSourceTest, SetsAndGetsGainOutsideCone)
{
	source->set_gain_outside_cone(0.5f);
	EXPECT_EQ(source->gain_outside_cone(), 0.5f);

	source->set_gain_outside_cone(1.0f, 0.1s);
	std::this_thread::sleep_for(0.2s);
	EXPECT_EQ(source->gain_outside_cone(), 1.0f);
}

/// @brief Tests whether the cone widths of an audio source can be set and gotten.
TEST_F(AudioSourceTest, SetsAndGetsConeWidths)
{
	source->set_cone_widths(60_degf, 120_degf);
	EXPECT_EQ(source->inner_cone_width(), 60_degf);
	EXPECT_EQ(source->outer_cone_width(), 120_degf);

	source->set_cone_widths(120_degf, 240_degf);
	std::this_thread::sleep_for(0.2s);
	EXPECT_EQ(source->inner_cone_width(), 120_degf);
	EXPECT_EQ(source->outer_cone_width(), 240_degf);
}

/// @brief Tests whether the origin of an audio source can be set and gotten.
TEST_F(AudioSourceTest, SetsAndGetsOrigin)
{
	source->set_origin(tr::audio_origin::listener);
	EXPECT_EQ(source->origin(), tr::audio_origin::listener);
	source->set_origin(tr::audio_origin::world);
	EXPECT_EQ(source->origin(), tr::audio_origin::world);
}

/// @brief Tests whether the position of an audio source can be set and gotten.
TEST_F(AudioSourceTest, SetsAndGetsPosition)
{
	const glm::vec3 first_position{100, 100, 100};
	const glm::vec3 second_position{200, 200, 200};

	source->set_position(first_position);
	EXPECT_EQ(source->position(), first_position);

	source->set_position(second_position, 0.1s);
	std::this_thread::sleep_for(0.2s);
	EXPECT_EQ(source->position(), second_position);
}

/// @brief Tests whether the velocity of an audio source can be set and gotten.
TEST_F(AudioSourceTest, SetsAndGetsVelocity)
{
	const glm::vec3 first_velocity{100, 100, 100};
	const glm::vec3 second_velocity{200, 200, 200};

	source->set_velocity(first_velocity);
	EXPECT_EQ(source->velocity(), first_velocity);

	source->set_velocity(second_velocity, 0.1s);
	std::this_thread::sleep_for(0.2s);
	EXPECT_EQ(source->velocity(), second_velocity);
}

/// @brief Tests whether the direction of an audio source can be set and gotten.
TEST_F(AudioSourceTest, SetsAndGetsDirection)
{
	const glm::vec3 first_direction{0, 1, 0};
	const glm::vec3 second_direction{1, 0, 0};

	source->set_direction(first_direction);
	EXPECT_EQ(source->direction(), first_direction);

	source->set_direction(second_direction, 0.1s);
	std::this_thread::sleep_for(0.2s);
	EXPECT_EQ(source->direction(), second_direction);
}

/// @brief Tests whether an audio buffer can be attached to an audio source.
TEST_F(AudioSourceTest, AttachesBuffer)
{
	source->attach(buffer);
	EXPECT_EQ(source->length(), 1.0s);

	EXPECT_EQ(source->state(), tr::audio_state::initial);

	source->set_offset(0.5s);
	source->play();
	EXPECT_EQ(source->state(), tr::audio_state::playing);
	source->pause();
	EXPECT_EQ(source->state(), tr::audio_state::paused);
	EXPECT_EQ(source->offset(), 0.5s);
	source->stop();
	EXPECT_EQ(source->state(), tr::audio_state::stopped);

	source->set_looping(true);
	EXPECT_TRUE(source->looping());

	source->set_loop_points(0.25s, 0.75s);
	EXPECT_EQ(source->loop_start(), 0.25s);
	EXPECT_EQ(source->loop_end(), 0.75s);
}

/// @brief Tests whether an audio stream can be attached to an audio source.
TEST_F(AudioSourceTest, AttachesStream)
{
	source->attach(std::move(stream));
	EXPECT_EQ(source->length(), 10.0s);

	source->set_offset(0.5s);
	EXPECT_EQ(source->offset(), 0.5s);

	source->set_looping(true);
	EXPECT_TRUE(source->looping());

	source->set_loop_points(0.25s, 0.75s);
	EXPECT_EQ(source->loop_start(), 0.25s);
	EXPECT_EQ(source->loop_end(), 0.75s);

	source->set_offset(tr::audio_source::start);
	EXPECT_EQ(source->state(), tr::audio_state::initial);
	source->play();
	EXPECT_EQ(source->state(), tr::audio_state::playing);
	source->pause();
	EXPECT_EQ(source->state(), tr::audio_state::paused);
	source->stop();
	EXPECT_EQ(source->state(), tr::audio_state::stopped);
}

/// @brief Tests whether the attachment can be removed from an audio source.
TEST_F(AudioSourceTest, RemovesAttachment)
{
	source->remove_attachment();

	EXPECT_EQ(source->length(), 0s);
	EXPECT_EQ(source->loop_start(), 0s);
	EXPECT_EQ(source->loop_end(), 0s);
	EXPECT_EQ(source->offset(), 0s);
}