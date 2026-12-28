/// @file
/// @brief Implements internal/image_unit.hpp.

#include "internal/opengl_definitions.hpp"
#include "internal/opengl_texture_format.hpp"
#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/internal/image_unit.hpp>
#include <tr/sysgfx/mutable_texture_view.hpp>

//

tr::internal::image_unit::image_unit(graphics_context& context) noexcept
	: m_handle{context.allocate_image_unit(), graphics_context_image_unit_freer{context}}
{
}

void tr::internal::image_unit::graphics_context_image_unit_freer::operator()(unsigned int id) const noexcept
{
	context->free_image_unit(id);
}

//

void tr::internal::image_unit::set(mutable_texture_view texture, image_access access) noexcept
{
	const unsigned int gl_access{std::to_underlying(access) + GL_READ_ONLY - 1};
	m_handle.get_deleter().context->gl().bind_image_texture(m_handle.get(), texture.gl_texture(), 0, false, 0, gl_access,
															internal::opengl_image_format(texture.format()));
}

//

unsigned int tr::internal::image_unit::handle() const noexcept
{
	return m_handle.get();
}