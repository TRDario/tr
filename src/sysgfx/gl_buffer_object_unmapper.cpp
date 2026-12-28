/// @file
/// @brief Implements internal/gl_buffer_object_unmapper.hpp.

#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/internal/gl_buffer_object_unmapper.hpp>

//

void tr::internal::gl_buffer_object_unmapper::operator()(unsigned int id) const noexcept
{
	context->gl().unmap_buffer(id);
}