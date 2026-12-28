/// @file
/// @brief Implements graphics_buffer_view.hpp.

#include "internal/opengl_definitions.hpp"
#include <tr/sysgfx/graphics_buffer_view.hpp>
#include <tr/sysgfx/graphics_context.hpp>

//

tr::graphics_buffer_view::graphics_buffer_view(graphics_context& context, unsigned int buffer, internal::graphics_object_id id) noexcept
	: m_context{context}
	, m_buffer{buffer}
	, m_id{id}
{
}

//

tr::graphics_context& tr::graphics_buffer_view::context() const noexcept
{
	return *m_context;
}

std::string tr::graphics_buffer_view::label() const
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

unsigned int tr::graphics_buffer_view::gl_buffer() const noexcept
{
	return m_buffer;
}

tr::internal::graphics_object_id tr::graphics_buffer_view::id() const noexcept
{
	return m_id;
}