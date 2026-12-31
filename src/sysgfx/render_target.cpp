/// @file
/// @brief Implements render_target.hpp.

#include "internal/checked_graphics_assert.hpp"
#include "internal/opengl_definitions.hpp"
#include <tr/sysgfx/framebuffer.hpp>
#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/internal/graphics_object_id.hpp>
#include <tr/sysgfx/render_target.hpp>
#include <tr/sysgfx/window_view.hpp>

//

tr::render_target::render_target(const graphics_context& context, internal::graphics_object_id framebuffer_id,
								 unsigned int framebuffer_handle, int framebuffer_height, rectangle<u16> viewport,
								 rectangle<u16> scissor_box) noexcept
	: m_context{context}
	, m_framebuffer_id{framebuffer_id}
	, m_framebuffer_handle{framebuffer_handle}
	, m_framebuffer_height{framebuffer_height}
	, m_viewport{viewport}
	, m_scissor_box{scissor_box}
{
	TR_CHECKED_GRAPHICS_ASSERT(framebuffer_handle == 0 ||
								   context.registry().registered(framebuffer_id, internal::graphics_object_type::framebuffer),
							   "Tried to construct a render target with an invalid framebuffer.");
	TR_ASSERT(viewport == viewport.canonical(), "Tried to construct a render target with a non-canonical viewport.");
	TR_ASSERT(scissor_box == scissor_box.canonical(), "Tried to construct a render target with a non-canonical scissor box.");
}

tr::render_target::render_target(const graphics_context& context) noexcept
	: render_target{
		  context,
		  internal::graphics_object_id::invalid,
		  0,
		  context.window().backbuffer_size().y,
		  rectangle<u16>{context.window().backbuffer_size()},
		  rectangle<u16>{context.window().backbuffer_size()},
	  }
{
}

tr::render_target::render_target(const framebuffer& framebuffer, glm::ivec2 framebuffer_size) noexcept
	: render_target{
		  framebuffer,
		  framebuffer_size.y,
		  rectangle<u16>{framebuffer_size},
		  rectangle<u16>{framebuffer_size},
	  }
{
}

tr::render_target::render_target(const framebuffer& framebuffer, int framebuffer_height, rectangle<u16> viewport,
								 rectangle<u16> scissor_box) noexcept
	: render_target{framebuffer.context(), framebuffer.id(), framebuffer.gl_framebuffer(), framebuffer_height, viewport, scissor_box}
{
}

//

const tr::graphics_context& tr::render_target::context() const noexcept
{
	return m_context;
}

glm::ivec2 tr::render_target::size() const noexcept
{
	return m_viewport.size;
}

tr::rectangle<tr::u16> tr::render_target::viewport() const noexcept
{
	return m_viewport;
}

tr::rectangle<tr::u16> tr::render_target::scissor_box() const noexcept
{
	return m_scissor_box;
}

std::string tr::render_target::label() const
{
	const internal::opengl& gl{m_context->gl()};
	if (m_framebuffer_handle != 0) {
		int label_length;
		gl.get_object_label(GL_FRAMEBUFFER, m_framebuffer_handle, 0, &label_length, nullptr);
		if (label_length > 0) {
			std::string label(label_length, '\0');
			gl.get_object_label(GL_FRAMEBUFFER, m_framebuffer_handle, label_length + 1, nullptr, label.data());
			return label;
		}
		else {
			return "<unnamed>";
		}
	}
	else {
		return std::format("<backbuffer of '{}'>", m_context->window().title());
	}
}

tr::internal::graphics_object_id tr::render_target::framebuffer_id() const noexcept
{
	return m_framebuffer_id;
}

unsigned int tr::render_target::gl_framebuffer() const noexcept
{
	return m_framebuffer_handle;
}

int tr::render_target::framebuffer_height() const noexcept
{
	return m_framebuffer_height;
}

//

tr::render_target tr::render_target::cropped(rectangle<u16> viewport) const noexcept
{
	viewport = viewport.canonical();

	TR_ASSERT(viewport.tl.x >= 0 && viewport.tl.y >= 0 && viewport.tl.x + viewport.size.x <= m_viewport.size.x &&
				  viewport.tl.y + viewport.size.y <= m_viewport.size.y,
			  "Tried to crop to out-of-bounds region from ({}, {}) to ({}, {}) in a render target with viewport size {}x{}.", viewport.tl.x,
			  viewport.tl.y, viewport.tl.x + viewport.size.x, viewport.tl.y + viewport.size.y, m_viewport.size.x, m_viewport.size.y);

	render_target cropped{*this};
	cropped.m_viewport.tl += viewport.tl;
	cropped.m_viewport.size = viewport.size;
	cropped.m_scissor_box = cropped.m_viewport;
	return cropped;
}

tr::render_target tr::render_target::scissored(rectangle<u16> scissor_box) const noexcept
{
	scissor_box = scissor_box.canonical();

	TR_ASSERT(scissor_box.tl.x >= 0 && scissor_box.tl.y >= 0 && scissor_box.tl.x + scissor_box.size.x <= m_viewport.size.x &&
				  scissor_box.tl.y + scissor_box.size.y <= m_viewport.size.y,
			  "Tried to set scissor box to out-of-bounds region from ({}, {}) to ({}, {}) in a render target with viewport size {}x{}.",
			  scissor_box.tl.x, scissor_box.tl.y, scissor_box.tl.x + scissor_box.size.x, scissor_box.tl.y + scissor_box.size.y,
			  m_viewport.size.x, m_viewport.size.y);

	render_target scissored{*this};
	scissored.m_scissor_box.tl = scissored.m_viewport.tl + scissor_box.tl;
	scissored.m_scissor_box.size = scissor_box.size;
	return scissored;
}