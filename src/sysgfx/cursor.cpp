/// @file
/// @brief Implements cursor.hpp.

#include <SDL3/SDL.h>
#include <tr/sysgfx/bitmap.hpp>
#include <tr/sysgfx/cursor.hpp>

//

tr::cursor_error::cursor_error(std::string_view description) noexcept
	: m_description{description}
	, m_details{SDL_GetError()}
{
}

std::string_view tr::cursor_error::name() const noexcept
{
	return "Cursor error";
}

std::string_view tr::cursor_error::description() const noexcept
{
	return m_description;
}

std::string_view tr::cursor_error::details() const noexcept
{
	return m_details;
}

//

tr::cursor::cursor(cursor_icon icon)
	: m_cursor{SDL_CreateSystemCursor(static_cast<SDL_SystemCursor>(icon))}
{
	if (!m_cursor) {
		throw out_of_memory{"cursor allocation"};
	}
}

tr::cursor::cursor(const bitmap& bitmap, glm::ivec2 focus)
{
	TR_ASSERT(!bitmap.empty(), "Tried to construct a cursor from an empty bitmap.");

	m_cursor.reset(SDL_CreateColorCursor(bitmap.sdl_surface(), focus.x, focus.y));
	if (!m_cursor) {
		throw out_of_memory{"cursor allocation"};
	}
}

void tr::cursor::sdl_cursor_deleter::operator()(SDL_Cursor* cursor) noexcept
{
	SDL_DestroyCursor(cursor);
}

//

SDL_Cursor* tr::cursor::sdl_cursor() const noexcept
{
	return m_cursor.get();
}

//

void tr::show_cursor()
{
	if (!SDL_ShowCursor()) {
		throw cursor_error("Failed to show mouse cursor.");
	}
}

void tr::hide_cursor()
{
	if (!SDL_HideCursor()) {
		throw cursor_error("Failed to hide mouse cursor.");
	}
}

void tr::set_cursor(const cursor& cursor)
{
	SDL_Cursor* sdl_cursor{cursor.sdl_cursor()};
	if (!sdl_cursor) {
		sdl_cursor = SDL_GetDefaultCursor();
		if (!sdl_cursor) {
			throw cursor_error("Failed to set default mouse cursor.");
		}
	}

	if (!SDL_SetCursor(sdl_cursor)) {
		throw cursor_error("Failed to set mouse cursor.");
	}
}