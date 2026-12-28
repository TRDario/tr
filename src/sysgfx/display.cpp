/// @file
/// @brief Implements display.hpp.

#include <SDL3/SDL.h>
#include <tr/sysgfx/display.hpp>
#include <tr/utility/defer.hpp>

//

tr::display_error::display_error(std::string&& description) noexcept
	: m_description{std::move(description)}
	, m_details{SDL_GetError()}
{
}

std::string_view tr::display_error::name() const noexcept
{
	return "Display error";
}

std::string_view tr::display_error::description() const noexcept
{
	return m_description;
}

std::string_view tr::display_error::details() const noexcept
{
	return m_details;
}

//

tr::display_view::display_view(u32 id) noexcept
	: m_id{id}
{
}

tr::zstring_view tr::display_view::name() const
{
	const char* const sdl_name{SDL_GetDisplayName(m_id)};
	if (!sdl_name) {
		throw display_error{"Failed to get the name of display {}", m_id};
	}
	return zstring_view{sdl_name};
}

glm::ivec2 tr::display_view::size() const
{
	const SDL_DisplayMode* const display_mode{SDL_GetDesktopDisplayMode(m_id)};
	if (!display_mode) {
		throw display_error{"Failed to get the size of display {} ({})", m_id, name()};
	}
	return glm::ivec2{display_mode->w, display_mode->h};
}

float tr::display_view::refresh_rate() const
{
	const SDL_DisplayMode* const display_mode{SDL_GetDesktopDisplayMode(m_id)};
	if (!display_mode) {
		throw display_error{"Failed to get the refresh rate of display {} ({})", m_id, name()};
	}
	return display_mode->refresh_rate;
}

tr::rectangle<int> tr::display_view::bounds() const
{
	SDL_Rect sdl_bounds;
	if (!SDL_GetDisplayBounds(m_id, &sdl_bounds)) {
		throw display_error{"Failed to get bounds of display {} ({}).", m_id, name()};
	}
	return rectangle<int>{sdl_bounds.x, sdl_bounds.y, sdl_bounds.w, sdl_bounds.h};
}

tr::rectangle<int> tr::display_view::usable_bounds() const
{
	SDL_Rect sdl_bounds;
	if (!SDL_GetDisplayUsableBounds(m_id, &sdl_bounds)) {
		throw display_error{"Failed to get usable bounds of display {} ({}).", m_id, name()};
	}
	return rectangle<int>{sdl_bounds.x, sdl_bounds.y, sdl_bounds.w, sdl_bounds.h};
}

glm::ivec2 tr::display_view::centered_window_position() const noexcept
{
	return glm::ivec2{static_cast<int>(SDL_WINDOWPOS_CENTERED_DISPLAY(m_id))};
}

glm::ivec2 tr::display_view::undefined_window_position() const noexcept
{
	return glm::ivec2{static_cast<int>(SDL_WINDOWPOS_UNDEFINED_DISPLAY(m_id))};
}

//

std::vector<tr::display_view> tr::displays()
{
	int display_count{0};
	SDL_DisplayID* const sdl_displays{SDL_GetDisplays(&display_count)};
	if (!sdl_displays) {
		throw display_error{"Failed to get a list of views to displays"};
	}
	TR_DEFER(SDL_free(sdl_displays));

	std::vector<display_view> displays;
	displays.reserve(display_count);
	for (int i = 0; i < display_count; ++i) {
		displays.emplace_back(display_view{sdl_displays[i]});
	}
	return displays;
}

tr::display_view tr::primary_display()
{
	const unsigned int id{SDL_GetPrimaryDisplay()};
	if (!id) {
		throw display_error{"Failed to get a view to the primary display"};
	}
	return display_view{id};
}

tr::u8 tr::max_msaa() noexcept
{
	constexpr u8 unknown{255};

	static u8 max{unknown};
	if (max == unknown) {
		max = 32;
		while (max > 0) {
			SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
			SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
			SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, max);
			SDL_Window* window{SDL_CreateWindow("", 500, 500, SDL_WINDOW_HIDDEN | SDL_WINDOW_OPENGL)};
			if (!window) {
				max /= 2;
				continue;
			}
			TR_DEFER(SDL_DestroyWindow(window));
			SDL_GLContext context{SDL_GL_CreateContext(window)};
			if (!context) {
				max /= 2;
				continue;
			}
			TR_DEFER(SDL_GL_DestroyContext(context));

			int real_samples;
			SDL_GL_GetAttribute(SDL_GL_MULTISAMPLESAMPLES, &real_samples);
			if (u8(real_samples) != max) {
				max /= 2;
				continue;
			}
			else {
				break;
			}
		}
	}
	return max;
}