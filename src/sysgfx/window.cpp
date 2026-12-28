/// @file
/// @brief Implements window.hpp.

#include <SDL3/SDL.h>
#include <tr/sysgfx/bitmap.hpp>
#include <tr/sysgfx/display.hpp>
#include <tr/sysgfx/window.hpp>
#include <tr/sysgfx/window_view.hpp>
#include <tr/utility/defer.hpp>
#ifdef _WIN32
#include <tr/sysgfx/mouse.hpp>
#endif

//

tr::window_open_error::window_open_error() noexcept
	: m_description{SDL_GetError()}
{
}

std::string_view tr::window_open_error::name() const noexcept
{
	return "Window opening error";
}

std::string_view tr::window_open_error::description() const noexcept
{
	return m_description;
}

std::string_view tr::window_open_error::details() const noexcept
{
	return std::string_view{};
}

//

tr::window::window(zstring_view title, window_parameters parameters)
{
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS,
						SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG | (parameters.debug_graphics_context * SDL_GL_CONTEXT_DEBUG_FLAG));
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_NO_ERROR, !parameters.debug_graphics_context);
	SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, true);
	SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, parameters.enable_depth_stencil ? 24 : 0);
	SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, parameters.enable_depth_stencil ? 8 : 0);
	SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, parameters.multisamples != 0);
	SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, parameters.multisamples);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, true);

	SDL_PropertiesID window_properties{SDL_CreateProperties()};
	TR_DEFER(SDL_DestroyProperties(window_properties));
	if (!SDL_SetStringProperty(window_properties, SDL_PROP_WINDOW_CREATE_TITLE_STRING, title.c_str()) ||
		!SDL_SetNumberProperty(window_properties, SDL_PROP_WINDOW_CREATE_X_NUMBER, parameters.position.x) ||
		!SDL_SetNumberProperty(window_properties, SDL_PROP_WINDOW_CREATE_Y_NUMBER, parameters.position.y) ||
		!SDL_SetBooleanProperty(window_properties, SDL_PROP_WINDOW_CREATE_HIDDEN_BOOLEAN, true) ||
		!SDL_SetBooleanProperty(window_properties, SDL_PROP_WINDOW_CREATE_OPENGL_BOOLEAN, true) ||
		!SDL_SetBooleanProperty(window_properties, SDL_PROP_WINDOW_CREATE_HIGH_PIXEL_DENSITY_BOOLEAN, true) ||
		!SDL_SetBooleanProperty(window_properties, SDL_PROP_WINDOW_CREATE_RESIZABLE_BOOLEAN, parameters.min_size != not_resizable) ||
		!SDL_SetBooleanProperty(window_properties, SDL_PROP_WINDOW_CREATE_BORDERLESS_BOOLEAN,
								parameters.display_mode == display_mode::fullscreen)) {
		throw window_open_error{};
	}

	if (parameters.size == tr::maximized) {
		const glm::ivec2 size{parameters.min_size != not_resizable ? parameters.min_size : glm::ivec2{640, 480}};
		if (!SDL_SetBooleanProperty(window_properties, SDL_PROP_WINDOW_CREATE_MAXIMIZED_BOOLEAN, true) ||
			!SDL_SetNumberProperty(window_properties, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, size.x) ||
			!SDL_SetNumberProperty(window_properties, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, size.y)) {
			throw window_open_error{};
		}
	}
	else {
		if (!SDL_SetNumberProperty(window_properties, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, parameters.size.x) ||
			!SDL_SetNumberProperty(window_properties, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, parameters.size.y)) {
			throw window_open_error{};
		}
	}
	m_window.reset(SDL_CreateWindowWithProperties(window_properties));
	if (!m_window) {
		throw window_open_error{};
	}
	if (parameters.min_size != not_resizable) {
		SDL_SetWindowMinimumSize(m_window.get(), parameters.min_size.x, parameters.min_size.y);
	}
}

void tr::window::sdl_window_deleter::operator()(SDL_Window* window) noexcept
{
	SDL_DestroyWindow(window);
}

//

void tr::window::set_title(zstring_view title)
{
	TR_ASSERT(!empty(), "Tried to set the title of an empty window.");

	window_view{m_window.get()}.set_title(title);
}

void tr::window::set_icon(const bitmap& bitmap)
{
	TR_ASSERT(!empty(), "Tried to set the icon of an empty window.");

	window_view{m_window.get()}.set_icon(bitmap);
}

void tr::window::set_size(glm::ivec2 size)
{
	TR_ASSERT(!empty(), "Tried to set the size of an empty window.");

	window_view{m_window.get()}.set_size(size);
}

void tr::window::set_position(glm::ivec2 position)
{
	TR_ASSERT(!empty(), "Tried to set the position of an empty window.");

	window_view{m_window.get()}.set_position(position);
}

void tr::window::set_display_mode(tr::display_mode display_mode)
{
	TR_ASSERT(!empty(), "Tried to set the display mode of an empty window.");

	window_view{m_window.get()}.set_display_mode(display_mode);
}

void tr::window::show()
{
	TR_ASSERT(!empty(), "Tried to show an empty window.");

	window_view{m_window.get()}.show();
}

void tr::window::hide()
{
	TR_ASSERT(!empty(), "Tried to hide an empty window.");

	window_view{m_window.get()}.hide();
}

void tr::window::raise()
{
	TR_ASSERT(!empty(), "Tried to raise an empty window.");

	window_view{m_window.get()}.raise();
}

void tr::window::enable_text_input() noexcept
{
	TR_ASSERT(!empty(), "Tried to enable text input on an empty window.");

	window_view{m_window.get()}.enable_text_input();
}

void tr::window::disable_text_input() noexcept
{
	TR_ASSERT(!empty(), "Tried to disable text input on an empty window.");

	window_view{m_window.get()}.disable_text_input();
}

void tr::window::set_vsync(vsync vsync)
{
	TR_ASSERT(!empty(), "Tried to set the vertical synchronisation configuration of an empty window.");

	window_view{m_window.get()}.set_vsync(vsync);
}

void tr::window::set_mouse_mode(mouse_mode mode)
{
	TR_ASSERT(!empty(), "Tried to set the mouse mode of an empty window.");

	window_view{m_window.get()}.set_mouse_mode(mode);
}

void tr::window::flip_backbuffer() noexcept
{
	TR_ASSERT(!empty(), "Tried to flip the backbuffer of an empty window.");

	window_view{m_window.get()}.flip_backbuffer();
}

//

bool tr::window::empty() const noexcept
{
	return !m_window;
}

tr::zstring_view tr::window::title() const noexcept
{
	TR_ASSERT(!empty(), "Tried to get the title of an empty window.");

	return window_view{m_window.get()}.title();
}

glm::ivec2 tr::window::size() const
{
	TR_ASSERT(!empty(), "Tried to get the size of an empty window.");

	return window_view{m_window.get()}.size();
}

glm::ivec2 tr::window::backbuffer_size() const
{
	TR_ASSERT(!empty(), "Tried to get the backbuffer size of an empty window.");

	return window_view{m_window.get()}.backbuffer_size();
}

float tr::window::pixel_density() const
{
	TR_ASSERT(!empty(), "Tried to get the pixel density of an empty window.");

	return window_view{m_window.get()}.pixel_density();
}

tr::display_view tr::window::display() const
{
	TR_ASSERT(!empty(), "Tried to get the display of an empty window.");

	return window_view{m_window.get()}.display();
}

tr::display_mode tr::window::display_mode() const noexcept
{
	TR_ASSERT(!empty(), "Tried to get the display mode of an empty window.");

	return window_view{m_window.get()}.display_mode();
}

bool tr::window::maximized() const noexcept
{
	TR_ASSERT(!empty(), "Tried to check if an empty window is maximized.");

	return window_view{m_window.get()}.maximized();
}

bool tr::window::minimized() const noexcept
{
	TR_ASSERT(!empty(), "Tried to check if an empty window is minimized.");

	return window_view{m_window.get()}.minimized();
}

bool tr::window::has_focus() const noexcept
{
	TR_ASSERT(!empty(), "Tried to check if an empty window has focus.");

	return window_view{m_window.get()}.has_focus();
}

tr::window::operator tr::window_view() noexcept
{
	TR_ASSERT(!empty(), "Tried to get a view to an empty window.");

	return window_view{m_window.get()};
}