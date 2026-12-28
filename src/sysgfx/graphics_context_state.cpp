/// @file
/// @brief Implements internal/graphics_context_state.hpp.

#include <tr/sysgfx/internal/graphics_context_state.hpp>
#include <tr/sysgfx/internal/graphics_object_registry.hpp>

//

#ifdef TR_ENABLE_CHECKED_GRAPHICS
void tr::internal::graphics_context_state::assert_draw(const graphics_object_registry& registry) const noexcept
{
	TR_ASSERT(framebuffer == graphics_object_id::invalid || registry.registered(framebuffer, graphics_object_type::framebuffer),
			  "Tried to perform a drawing operation with an invalid set render target.");
	TR_ASSERT(registry.registered(shader_pipeline, graphics_object_type::shader_pipeline),
			  "Tried to perform a drawing operation with an invalid set shader pipeline.");
	TR_ASSERT(registry.registered(vertex_array, graphics_object_type::vertex_array),
			  "Tried to perform a drawing operation with an invalid set vertex array.");
}
#endif