/// @file
/// @brief Implements graphics_context.hpp.

#include "internal/checked_graphics_assert.hpp"
#include "internal/opengl_debug_callback.hpp"
#include "internal/opengl_definitions.hpp"
#include <SDL3/SDL.h>
#include <tr/sysgfx/blending.hpp>
#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/shader.hpp>
#include <tr/sysgfx/shader_pipeline.hpp>
#include <tr/sysgfx/texture.hpp>
#include <tr/sysgfx/window_view.hpp>

//

namespace tr::internal
{
	namespace
	{
		/// @brief Pointer to the current graphics context.
		thread_local SDL_GLContextState* current_graphics_context{nullptr};
	} // namespace
} // namespace tr::internal

//

tr::graphics_context_init_error::graphics_context_init_error()
	: m_description{SDL_GetError()}
{
}

std::string_view tr::graphics_context_init_error::name() const noexcept
{
	return "Graphics context opening error";
}

std::string_view tr::graphics_context_init_error::description() const noexcept
{
	return m_description;
}

std::string_view tr::graphics_context_init_error::details() const noexcept
{
	return std::string_view{};
}

//

tr::graphics_context::graphics_context(window_view window)
	: m_window{window.sdl_window()}
	, m_context{SDL_GL_CreateContext(m_window)}
	, m_state{.viewport{window.size()}, .scissor_box{window.size()}}
{
	if (!m_context) {
		throw graphics_context_init_error{};
	}

	const internal::opengl& gl{this->gl()};
	int context_flags;
	gl.get_integer_v(GL_CONTEXT_FLAGS, &context_flags);
	if (context_flags & GL_CONTEXT_FLAG_DEBUG_BIT) {
		gl.enable(GL_DEBUG_OUTPUT);
#ifdef TR_ENABLE_CHECKED_GRAPHICS
		gl.enable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
#endif
		gl.set_debug_message_callback(internal::opengl_debug_callback, nullptr);
		gl.set_debug_message_control(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, NULL, GL_TRUE);
		gl.set_debug_message_control(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION, 0, NULL, GL_FALSE);
	}
}

void tr::graphics_context::sdl_gl_context_deleter::operator()(SDL_GLContextState* context) const noexcept
{
	TR_CHECKED_GRAPHICS_ASSERT(registry.empty(),
							   "Tried to destroy a graphics context while one or more associated objects are still alive on it.");

	if (internal::current_graphics_context == context) {
		internal::current_graphics_context = nullptr;
	}
	SDL_GL_DestroyContext(context);
}

//

void tr::graphics_context::set_wireframe_mode(bool enabled) noexcept
{
	if (m_state.wireframe_mode_enabled != enabled) {
		gl().set_polygon_mode(GL_FRONT_AND_BACK, enabled ? GL_LINE : GL_FILL);
		m_state.wireframe_mode_enabled = enabled;
		TR_LOG_TRACE("gfx", "{} wireframe mode on context at {}.", enabled ? "Enabled" : "Disabled", static_cast<void*>(this));
	}
}

void tr::graphics_context::set_face_culling(bool enabled) noexcept
{
	if (m_state.face_culling_enabled != enabled) {
		const internal::opengl& gl{this->gl()};
		enabled ? gl.enable(GL_CULL_FACE) : gl.disable(GL_CULL_FACE);
		m_state.face_culling_enabled = enabled;
		TR_LOG_TRACE("gfx", "{} face culling on context at {}.", enabled ? "Enabled" : "Disabled", static_cast<void*>(this));
	}
}

void tr::graphics_context::set_depth_testing(bool enabled) noexcept
{
	if (m_state.depth_testing_enabled != enabled) {
		const internal::opengl& gl{this->gl()};
		enabled ? gl.enable(GL_DEPTH_TEST) : gl.disable(GL_DEPTH_TEST);
		m_state.depth_testing_enabled = enabled;
		TR_LOG_TRACE("gfx", "{} depth testing on context at {}.", enabled ? "Enabled" : "Disabled", static_cast<void*>(this));
	}
}

void tr::graphics_context::set_blending(bool enabled) noexcept
{
	if (m_state.blending_enabled != enabled) {
		const internal::opengl& gl{this->gl()};
		enabled ? gl.enable(GL_BLEND) : gl.disable(GL_BLEND);
		m_state.blending_enabled = enabled;
		TR_LOG_TRACE("gfx", "{} blending mode on context at {}.", enabled ? "Enabled" : "Disabled", static_cast<void*>(this));
	}
}

void tr::graphics_context::set_blending_mode(const tr::blending_mode& blending_mode) noexcept
{
	if (m_state.blending_mode != blending_mode) {
		const internal::opengl& gl{this->gl()};
		gl.set_separate_blend_equations(std::to_underlying(blending_mode.rgb_fn), std::to_underlying(blending_mode.alpha_fn));
		gl.set_separate_blend_function(std::to_underlying(blending_mode.rgb_src), std::to_underlying(blending_mode.rgb_dst),
									   std::to_underlying(blending_mode.alpha_src), std::to_underlying(blending_mode.alpha_dst));
		m_state.blending_mode = blending_mode;
		TR_LOG_TRACE("gfx", "Setting blending mode of context at {}.", static_cast<void*>(this));
	}
}

void tr::graphics_context::set_render_target(render_target target) noexcept
{
	const internal::graphics_object_id framebuffer_id{target.framebuffer_id()};

	TR_CHECKED_GRAPHICS_ASSERT(&target.context() == this, "Tried to set render target to a context it is not associated with.");
	TR_CHECKED_GRAPHICS_ASSERT(framebuffer_id == internal::graphics_object_id::invalid ||
								   registry().registered(framebuffer_id, internal::graphics_object_type::framebuffer),
							   "Tried to set invalid render target to a context.");

	const internal::opengl& gl{this->gl()};

	if (m_state.framebuffer != framebuffer_id) {
		TR_LOG_TRACE("gfx", "Setting framebuffer {} to context at {}.", target, static_cast<void*>(this));
		gl.bind_framebuffer(GL_DRAW_FRAMEBUFFER, target.gl_framebuffer());
		m_state.framebuffer = framebuffer_id;
	}

	if (const rectangle<u16> viewport{target.viewport()}; m_state.viewport != viewport) {
		const int viewport_bottom{target.framebuffer_height() - viewport.tl.y - viewport.size.y};
		gl.set_viewport(viewport.tl.x, viewport_bottom, viewport.size.x, viewport.size.y);
		m_state.viewport = viewport;
	}

	if (const rectangle<u16> scissor_box{target.scissor_box()}; m_state.scissor_box != scissor_box) {
		const int scissor_box_bottom{target.framebuffer_height() - scissor_box.tl.y - scissor_box.size.y};
		gl.set_scissor(scissor_box.tl.x, scissor_box_bottom, scissor_box.size.x, scissor_box.size.y);
		m_state.scissor_box = scissor_box;
	}
}

void tr::graphics_context::set_shader_pipeline(const shader_pipeline& pipeline) noexcept
{
	TR_ASSERT(&pipeline.context() == this, "Tried to set shader pipeline {} to a context it is not associated with.", pipeline);
	TR_CHECKED_GRAPHICS_ASSERT(registry().registered(pipeline.vertex_shader_id(), internal::graphics_object_type::shader),
							   "Tried to set shader pipeline {} with an invalidated or unset vertex shader.", pipeline);
	TR_CHECKED_GRAPHICS_ASSERT(registry().registered(pipeline.fragment_shader_id(), internal::graphics_object_type::shader),
							   "Tried to set shader pipeline {} with an invalidated or unset fragment shader.", pipeline);

	const internal::opengl& gl{this->gl()};
	if (m_state.shader != internal::graphics_object_id::invalid) {
		gl.use_program(0);
		m_state.shader = internal::graphics_object_id::invalid;
	}

	if (internal::graphics_object_id id{pipeline.id()}; m_state.shader_pipeline != id) {
		TR_LOG_TRACE("gfx", "Setting shader pipeline {} to context at {}.", pipeline, static_cast<void*>(this));
		gl.bind_program_pipeline(pipeline.gl_pipeline());
		m_state.shader_pipeline = id;
	}
}

void tr::graphics_context::set_vertex_array(const vertex_array& array) noexcept
{
	TR_ASSERT(!array.empty(), "Tried to set an empty vertex array to a graphics context.");
	TR_ASSERT(&array.context() == this, "Tried to set vertex array {} to a context it is not associated with.", array);

	if (internal::graphics_object_id id{array.id()}; m_state.vertex_array != id) {
		TR_LOG_TRACE("gfx", "Setting vertex array {} to context at {}.", array, static_cast<void*>(this));
		gl().bind_vertex_array(array.gl_vertex_array());
		m_state.vertex_array = id;
	}
}

//

tr::graphics_context_info tr::graphics_context::info() const noexcept
{
	using get_string_t = const unsigned char* (*)(unsigned int);
	const get_string_t gl_get_string{gl().get_string};
	return {
		reinterpret_cast<const char*>(gl_get_string(GL_VENDOR)),
		reinterpret_cast<const char*>(gl_get_string(GL_RENDERER)),
		reinterpret_cast<const char*>(gl_get_string(GL_VERSION)),
	};
}

tr::window_view tr::graphics_context::window() const noexcept
{
	return window_view{m_window};
}

tr::render_target tr::graphics_context::backbuffer() const noexcept
{
	return render_target{*this};
}

bool tr::graphics_context::wireframe_mode_enabled() const noexcept
{
	return m_state.wireframe_mode_enabled;
}

bool tr::graphics_context::face_culling_enabled() const noexcept
{
	return m_state.face_culling_enabled;
}

bool tr::graphics_context::depth_testing_enabled() const noexcept
{
	return m_state.depth_testing_enabled;
}

bool tr::graphics_context::blending_enabled() const noexcept
{
	return m_state.blending_enabled;
}

const tr::blending_mode& tr::graphics_context::active_blending_mode() const noexcept
{
	return m_state.blending_mode;
}

SDL_GLContextState* tr::graphics_context::sdl_context() const noexcept
{
	return m_context.get();
}

const tr::internal::opengl& tr::graphics_context::gl() const noexcept
{
	if (SDL_GLContextState* const context_ptr{m_context.get()}; internal::current_graphics_context != context_ptr) {
		TR_LOG_TRACE("gfx", "Setting graphics context at {} as current.", static_cast<void*>(context_ptr));
		SDL_GL_MakeCurrent(m_window, context_ptr);
		internal::current_graphics_context = context_ptr;
	}
	return m_gl;
}

#ifdef TR_ENABLE_CHECKED_GRAPHICS
tr::internal::graphics_object_registry& tr::graphics_context::registry() noexcept
{
	return m_context.get_deleter().registry;
}

const tr::internal::graphics_object_registry& tr::graphics_context::registry() const noexcept
{
	return m_context.get_deleter().registry;
}
#endif

//

//

void tr::graphics_context::clear(rgba<float> color) noexcept
{
	const internal::opengl& gl{this->gl()};
	gl.set_clear_color(color.r, color.g, color.b, color.a);
	gl.clear(GL_COLOR_BUFFER_BIT);
}

void tr::graphics_context::clear(rgba<float> color, double depth, int stencil) noexcept
{
	const internal::opengl& gl{this->gl()};
	gl.set_clear_color(color.r, color.g, color.b, color.a);
	gl.set_clear_depth(depth);
	gl.set_clear_stencil(stencil);
	gl.clear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}

void tr::graphics_context::draw(primitive type, usize offset, usize vertices) noexcept
{
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	m_state.assert_draw(registry());
#endif

	gl().draw_arrays(std::to_underlying(type), static_cast<int>(offset), static_cast<int>(vertices));
}

void tr::graphics_context::draw_instances(primitive type, usize offset, usize vertices, int instances) noexcept
{
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	m_state.assert_draw(registry());
#endif

	gl().draw_arrays_instanced(std::to_underlying(type), static_cast<int>(offset), static_cast<int>(vertices), instances);
}

void tr::graphics_context::draw_indexed(primitive type, usize offset, usize indices) noexcept
{
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	m_state.assert_draw(registry());
#endif

	const void* const byte_offset{reinterpret_cast<const void*>(offset * sizeof(u16))};
	gl().draw_elements(std::to_underlying(type), static_cast<int>(indices), GL_UNSIGNED_SHORT, byte_offset);
}

void tr::graphics_context::draw_indexed_instances(primitive type, usize offset, usize indices, int instances) noexcept
{
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	m_state.assert_draw(registry());
#endif

	const void* const byte_offset{reinterpret_cast<const void*>(offset * sizeof(u16))};
	gl().draw_elements_instanced(std::to_underlying(type), static_cast<int>(indices), GL_UNSIGNED_SHORT, byte_offset, instances);
}

void tr::graphics_context::dispatch_compute_shader(const compute_shader& shader, glm::uvec3 groups) noexcept
{
	TR_ASSERT(!shader.empty(), "Tried to dispatch an empty compute shader to a context.");
	TR_ASSERT(&shader.context() == this, "Tried to dispatch shader {} on a context it is not associated with.", shader);

	const internal::opengl& gl{this->gl()};
	if (internal::graphics_object_id id{shader.id()}; m_state.shader != id) {
		TR_LOG_TRACE("gfx", "Setting shader program {} on context.", shader);
		gl.use_program(shader.gl_program());
		m_state.shader = id;
	}
	gl.dispatch_compute_shader(groups.x, groups.y, groups.z);
}

//

int tr::graphics_context::allocate_texture_unit() noexcept
{
	for (usize free_index{0}; free_index < m_allocated_texture_units.size(); ++free_index) {
		if (!m_allocated_texture_units[free_index]) {
			m_allocated_texture_units[free_index] = true;
			return static_cast<int>(free_index);
		}
	}
	TR_ASSERT(false, "Tried to allocate more than 80 texture units simultaneously on a graphics context.");
	TR_UNREACHABLE;
}

unsigned int tr::graphics_context::allocate_image_unit() noexcept
{
	for (unsigned int free_index{0}; free_index < m_allocated_image_units.size(); ++free_index) {
		if (!m_allocated_image_units[free_index]) {
			m_allocated_image_units[free_index] = true;
			return free_index;
		}
	}
	TR_ASSERT(false, "Tried to allocate more than 80 image units simultaneously on a graphics context.");
	TR_UNREACHABLE;
}

void tr::graphics_context::free_texture_unit(int texture_unit) noexcept
{
	TR_ASSERT(m_allocated_texture_units[texture_unit], "Tried to free already free texture unit.");

	m_allocated_texture_units[texture_unit] = false;
}

void tr::graphics_context::free_image_unit(unsigned int image_unit) noexcept
{
	TR_ASSERT(m_allocated_image_units[image_unit], "Tried to free already free image unit.");

	m_allocated_image_units[image_unit] = false;
}