/// @file
/// @brief Implements framebuffer.hpp.

#include "internal/opengl_definitions.hpp"
#include <tr/sysgfx/framebuffer.hpp>
#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/texture_view.hpp>
#include <tr/utility/out_handle.hpp>

//

tr::framebuffer::framebuffer(graphics_context& context, std::string_view label) noexcept
	: m_framebuffer{gl_framebuffer_object_deleter{context}}
{
	context.gl().create_framebuffers(1, out_handle{m_framebuffer});
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	context.registry().register_id(m_framebuffer.get_deleter().id.get(), internal::graphics_object_type::framebuffer);
#endif
	if (!label.empty()) {
		set_label(label);
	}
}

void tr::framebuffer::gl_framebuffer_object_deleter::operator()(unsigned int handle) const noexcept
{
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	context->registry().unregister_id(id.get());
#endif
	context->gl().delete_framebuffers(1, &handle);
}

//

void tr::framebuffer::attach(attachment attachment, texture_view texture) noexcept
{
	context().gl().set_framebuffer_texture(gl_framebuffer(), std::to_underlying(attachment), texture.gl_texture(), 0);
}

void tr::framebuffer::detach(attachment attachment) noexcept
{
	context().gl().set_framebuffer_texture(gl_framebuffer(), std::to_underlying(attachment), 0, 0);
}

void tr::framebuffer::set_label(std::string_view label) noexcept
{
	context().gl().set_object_label(GL_FRAMEBUFFER, gl_framebuffer(), static_cast<int>(label.size()), label.data());
}

//

tr::graphics_context& tr::framebuffer::context() const noexcept
{
	return *m_framebuffer.get_deleter().context;
}

std::string tr::framebuffer::label() const
{
	const unsigned int gl_framebuffer{this->gl_framebuffer()};
	const internal::opengl& gl{context().gl()};

	int label_length;
	gl.get_object_label(GL_FRAMEBUFFER, gl_framebuffer, 0, &label_length, nullptr);
	if (label_length > 0) {
		std::string label_string(label_length, '\0');
		gl.get_object_label(GL_FRAMEBUFFER, gl_framebuffer, label_length + 1, nullptr, label_string.data());
		return label_string;
	}
	else {
		return "<unnamed>";
	}
}

unsigned int tr::framebuffer::gl_framebuffer() const noexcept
{
	if (!m_framebuffer) {
		context().gl().create_framebuffers(1, out_handle{m_framebuffer});
	}
	return m_framebuffer.get();
}

tr::internal::graphics_object_id tr::framebuffer::id() const noexcept
{
	unique_handle<internal::graphics_object_id, internal::graphics_object_id::invalid>& id_handle{m_framebuffer.get_deleter().id};
	if (!id_handle) {
		id_handle.reset(internal::generate_graphics_object_id());
#ifdef TR_ENABLE_CHECKED_GRAPHICS
		context().registry().register_id(id_handle.get(), internal::graphics_object_type::framebuffer);
#endif
	}
	return id_handle.get();
}