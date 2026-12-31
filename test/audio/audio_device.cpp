/// @file
/// @brief Tests audio/audio_device.hpp.

#include <gtest/gtest.h>
#include <tr/audio/audio_device.hpp>
#include <tr/audio/audio_device_list_view.hpp>

//

/// @brief Tests getting available audio devices.
TEST(AudioDeviceTest, GetsAvailableAudioDevices)
{
	const tr::audio_device_list_view audio_devices{tr::available_audio_devices()};
	for (tr::zstring_view device_name : audio_devices) {
		tr::audio_device device{device_name};
		EXPECT_EQ(device.name(), device_name);
	}
}