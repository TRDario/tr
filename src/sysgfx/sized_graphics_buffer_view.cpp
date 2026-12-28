/// @file
/// @brief Implements sized_graphics_buffer_view.hpp.

#include "internal/opengl_definitions.hpp"
#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/sized_graphics_buffer_view.hpp>

//

tr::sized_graphics_buffer_view::sized_graphics_buffer_view(graphics_context& context, unsigned int buffer, internal::graphics_object_id id,
														   usize size) noexcept
	: m_context{context}
	, m_buffer{buffer}
	, m_id{id}
	, m_size{size}
{
}

//

tr::graphics_context& tr::sized_graphics_buffer_view::context() const noexcept
{
	return *m_context;
}

tr::usize tr::sized_graphics_buffer_view::size() const noexcept
{
	return m_size;
}

std::string tr::sized_graphics_buffer_view::label() const
{
	const internal::opengl& gl{m_context->gl()};
	int label_length;
	gl.get_object_label(GL_BUFFER, m_buffer, 0, &label_length, nullptr);
	if (label_length > 0) {
		std::string label_string(label_length, '\0');
		gl.get_object_label(GL_BUFFER, m_buffer, label_length + 1, nullptr, label_string.data());
		return label_string;
	}
	else {
		return "<unnamed>";
	}
}

unsigned int tr::sized_graphics_buffer_view::gl_buffer() const noexcept
{
	return m_buffer;
}

tr::internal::graphics_object_id tr::sized_graphics_buffer_view::id() const noexcept
{
	return m_id;
}