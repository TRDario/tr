/// @file
/// @brief Implements event_types.hpp.

#include "internal/convert_sdl_keymods.hpp"
#include <SDL3/SDL.h>
#include <tr/sysgfx/event_types.hpp>
#include <tr/sysgfx/event_view.hpp>

//

tr::key_down_event::key_down_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().key.windowID)}
{
	const SDL_KeyboardEvent& sdl{event.sdl_event().key};
	repeat = sdl.repeat;
	scan = static_cast<scancode>(sdl.scancode);
	key = static_cast<keycode>(sdl.key);
	mods = internal::convert_sdl_keymods(sdl.mod);
}

//

tr::key_up_event::key_up_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().key.windowID)}
{
	const SDL_KeyboardEvent& sdl{event.sdl_event().key};
	scan = static_cast<scancode>(sdl.scancode);
	key = static_cast<keycode>(sdl.key);
	mods = internal::convert_sdl_keymods(sdl.mod);
}

//

tr::text_input_event::text_input_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().text.windowID)}
	, text{event.sdl_event().text.text}
{
}

//

tr::mouse_motion_event::mouse_motion_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().motion.windowID)}
{
	const SDL_MouseMotionEvent& sdl{event.sdl_event().motion};
	buttons = static_cast<mouse_button>(sdl.state);
	position = glm::vec2{sdl.x, sdl.y};
	delta = glm::vec2{sdl.xrel, sdl.yrel};
}

//

tr::mouse_down_event::mouse_down_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().button.windowID)}
{
	const SDL_MouseButtonEvent& sdl{event.sdl_event().button};
	button = static_cast<mouse_button>(1 << (sdl.button - 1));
	clicks = sdl.clicks;
	position = glm::vec2{sdl.x, sdl.y};
}

//

tr::mouse_up_event::mouse_up_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().button.windowID)}
{
	const SDL_MouseButtonEvent& sdl{event.sdl_event().button};
	button = static_cast<mouse_button>(1 << (sdl.button - 1));
	position = glm::vec2{sdl.x, sdl.y};
}

//

tr::mouse_wheel_event::mouse_wheel_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().wheel.windowID)}
{
	const SDL_MouseWheelEvent& sdl{event.sdl_event().wheel};
	delta = {sdl.x, sdl.y};
	mouse_position = glm::vec2{sdl.mouse_x, sdl.mouse_y};
}

//

tr::window_show_event::window_show_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().window.windowID)}
{
}

//

tr::window_hide_event::window_hide_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().window.windowID)}
{
}

//

tr::backbuffer_resize_event::backbuffer_resize_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().window.windowID)}
	, size{event.sdl_event().window.data1, event.sdl_event().window.data2}
{
}

//

tr::window_mouse_enter_event::window_mouse_enter_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().window.windowID)}
{
}

//

tr::window_mouse_leave_event::window_mouse_leave_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().window.windowID)}
{
}

//

tr::window_gain_focus_event::window_gain_focus_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().window.windowID)}
{
}

//

tr::window_lose_focus_event::window_lose_focus_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().window.windowID)}
{
}

//

tr::window_move_event::window_move_event(event_view event) noexcept
	: window{SDL_GetWindowFromID(event.sdl_event().window.windowID)}
	, position{event.sdl_event().window.data1, event.sdl_event().window.data2}
{
}