/// @file
/// @brief Implements audio_device.hpp.

#include <AL/alc.h>
#include <tr/audio/audio_device.hpp>
#include <tr/utility/macro.hpp>

//

std::string_view tr::audio_device_open_error::name() const noexcept
{
	return "Audio device opening error";
}

std::string_view tr::audio_device_open_error::description() const noexcept
{
	return std::string_view{};
}

std::string_view tr::audio_device_open_error::details() const noexcept
{
	return std::string_view{};
}

//

tr::audio_device::audio_device(zstring_view name)
	: m_device{alcOpenDevice(name.c_str())}
{
	if (!m_device) {
		throw audio_device_open_error{};
	}
}

void tr::audio_device::alc_device_closer::operator()(ALCdevice* device) noexcept
{
	[[maybe_unused]] const ALCboolean closed{alcCloseDevice(device)};
	TR_ASSERT(closed, "Tried to close audio device '{}' which still has active contexts.", alcGetString(device, ALC_DEVICE_SPECIFIER));
}

//

tr::zstring_view tr::audio_device::name() const noexcept
{
	return alcGetString(alc_device(), ALC_DEVICE_SPECIFIER);
}

ALCdevice* tr::audio_device::alc_device() const noexcept
{
	return m_device.get();
}