/// @file
/// @brief Implements window_view.hpp.

#include <SDL3/SDL.h>
#include <tr/sysgfx/bitmap.hpp>
#include <tr/sysgfx/display.hpp>
#include <tr/sysgfx/window_view.hpp>

//

tr::window_error::window_error(std::string&& description) noexcept
	: m_description{description}
	, m_details{SDL_GetError()}
{
}

std::string_view tr::window_error::name() const noexcept
{
	return "Window error";
}

std::string_view tr::window_error::description() const noexcept
{
	return m_description;
}

std::string_view tr::window_error::details() const noexcept
{
	return m_details;
}

//

tr::window_view::window_view(SDL_Window* window) noexcept
	: m_window{window}
{
	TR_ASSERT(window, "Tried to create a view to an invalid window.");
}

//

void tr::window_view::set_title(zstring_view new_title) const
{
	if (!SDL_SetWindowTitle(m_window, new_title.c_str())) {
		throw window_error{"Failed to rename window from '{}' to '{}'", title(), new_title};
	}
}

void tr::window_view::set_icon(const bitmap& bitmap) const
{
	TR_ASSERT(!bitmap.empty(), "Tried to set empty bitmap as icon of window '{}'", title());

	if (!SDL_SetWindowIcon(m_window, bitmap.sdl_surface())) {
		throw window_error{"Failed to set icon of window '{}'", title()};
	}
}

void tr::window_view::set_size(glm::ivec2 size) const
{
	if (!SDL_SetWindowSize(m_window, size.x, size.y)) {
		throw window_error{"Failed to set size of window '{}'", title()};
	}
}

void tr::window_view::set_position(glm::ivec2 position) const
{
	if (!SDL_SetWindowPosition(m_window, position.x, position.y)) {
		throw window_error{"Failed to set position of window '{}'", title()};
	}
}

void tr::window_view::set_display_mode(tr::display_mode display_mode) const
{
	if (!SDL_SetWindowFullscreen(m_window, std::to_underlying(display_mode))) {
		throw window_error{"Failed to set the display mode of window '{}' to '{}'", title(), display_mode};
	}
}

void tr::window_view::show() const
{
	if (!SDL_ShowWindow(m_window)) {
		throw window_error{"Failed to show window '{}'", title()};
	}
}

void tr::window_view::hide() const
{
	if (!SDL_HideWindow(m_window)) {
		throw window_error{"Failed to hide window '{}'", title()};
	}
}

void tr::window_view::raise() const
{
	if (!SDL_RaiseWindow(m_window)) {
		throw window_error{"Failed to raise window '{}'", title()};
	}
}

void tr::window_view::set_vsync(vsync vsync) const
{
	if (!SDL_GL_SetSwapInterval(std::to_underlying(vsync))) {
		if (vsync == vsync::adaptive) {
			set_vsync(vsync::enabled);
		}
		else {
			throw window_error{"Failed to set V-sync for window '{}'", title()};
		}
	}
}

void tr::window_view::enable_text_input() const noexcept
{
	SDL_StartTextInput(m_window);
}

void tr::window_view::disable_text_input() const noexcept
{
	SDL_StopTextInput(m_window);
}

void tr::window_view::set_mouse_mode(mouse_mode mode) const
{
	if (!SDL_SetWindowRelativeMouseMode(m_window, std::to_underlying(mode))) {
		throw window_error("Failed to set mouse mode on window '{}'.", title());
	}
}

void tr::window_view::flip_backbuffer() const noexcept
{
	SDL_GL_SwapWindow(m_window);
}

//

tr::zstring_view tr::window_view::title() const noexcept
{
	return SDL_GetWindowTitle(m_window);
}

glm::ivec2 tr::window_view::size() const
{
	glm::ivec2 size;
	return SDL_GetWindowSize(m_window, &size.x, &size.y) ? size : throw window_error{"Failed to get size of window '{}'", title()};
}

glm::ivec2 tr::window_view::backbuffer_size() const
{
	glm::ivec2 size;
	return SDL_GetWindowSizeInPixels(m_window, &size.x, &size.y) ? size : throw window_error{"Failed to get size of window '{}'", title()};
}

float tr::window_view::pixel_density() const
{
	const float density{SDL_GetWindowPixelDensity(m_window)};
	return density != 0.0f ? density : throw window_error{"Failed to get pixel density of window '{}'", title()};
}

tr::display_view tr::window_view::display() const
{
	const u32 display_id{SDL_GetDisplayForWindow(m_window)};
	if (!display_id) {
		throw window_error{"Failed to get display of window '{}'", title()};
	}
	return display_view{display_id};
}

tr::display_mode tr::window_view::display_mode() const noexcept
{
	return tr::display_mode{static_cast<bool>(SDL_GetWindowFlags(m_window) & SDL_WINDOW_FULLSCREEN)};
}

bool tr::window_view::maximized() const noexcept
{
	return SDL_GetWindowFlags(m_window) & SDL_WINDOW_MAXIMIZED;
}

bool tr::window_view::minimized() const noexcept
{
	return SDL_GetWindowFlags(m_window) & SDL_WINDOW_MINIMIZED;
}

bool tr::window_view::has_focus() const noexcept
{
	return SDL_GetWindowFlags(m_window) & SDL_WINDOW_INPUT_FOCUS;
}

SDL_Window* tr::window_view::sdl_window() const noexcept
{
	return m_window;
}