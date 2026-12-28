/// @file
/// @brief Implements mutable_texture_view.hpp.

#include <tr/sysgfx/mutable_texture_view.hpp>
#include <tr/sysgfx/texture_view.hpp>
#include <tr/utility/macro.hpp>

//

tr::mutable_texture_view::mutable_texture_view(unsigned int handle, pixel_format format) noexcept
	: m_texture{handle}
	, m_format{format}
{
}

//

bool tr::mutable_texture_view::empty() const noexcept
{
	return m_texture == 0;
}

tr::pixel_format tr::mutable_texture_view::format() const noexcept
{
	TR_ASSERT(!empty(), "Tried to get format of an empty texture view.");

	return m_format;
}

tr::mutable_texture_view::operator tr::texture_view() const noexcept
{
	return texture_view{m_texture};
}

unsigned int tr::mutable_texture_view::gl_texture() const noexcept
{
	return m_texture;
}