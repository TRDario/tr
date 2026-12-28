/// @file
/// @brief Implements texture_view.hpp.

#include <tr/sysgfx/texture_view.hpp>

//

tr::texture_view::texture_view(unsigned int handle) noexcept
	: m_texture{handle}
{
}

//

bool tr::texture_view::empty() const noexcept
{
	return m_texture == 0;
}

unsigned int tr::texture_view::gl_texture() const noexcept
{
	return m_texture;
}