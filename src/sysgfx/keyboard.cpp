/// @file
/// @brief Implements keyboard.hpp.

#include <SDL3/SDL.h>
#include <tr/sysgfx/keyboard.hpp>

//

tr::zstring_view tr::name(scancode key) noexcept
{
	return SDL_GetScancodeName(static_cast<SDL_Scancode>(key));
}

tr::zstring_view tr::localized_name(scancode key) noexcept
{
	return SDL_GetKeyName(SDL_GetKeyFromScancode(static_cast<SDL_Scancode>(key), 0, false));
}

tr::zstring_view tr::name(keycode key) noexcept
{
	return SDL_GetKeyName(static_cast<SDL_Keycode>(key));
}