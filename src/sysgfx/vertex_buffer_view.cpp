/// @file
/// @brief Implements vertex_buffer_view.hpp.

#include "internal/opengl_definitions.hpp"
#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/vertex_buffer_view.hpp>

//

#ifdef TR_ENABLE_CHECKED_GRAPHICS
tr::vertex_buffer_view::vertex_buffer_view(graphics_context& context, unsigned int buffer, internal::graphics_object_id id, u32 offset,
										   u32 stride, std::span<const vertex_attribute> vertex_attributes) noexcept
	: m_context{context}
	, m_buffer{buffer}
	, m_id{id}
	, m_offset{offset}
	, m_stride{stride}
	, m_vertex_attributes{vertex_attributes}
{
}
#else
tr::vertex_buffer_view::vertex_buffer_view(graphics_context& context, unsigned int buffer, internal::graphics_object_id id, u32 offset,
										   u32 stride) noexcept
	: m_context{context}
	, m_buffer{buffer}
	, m_id{id}
	, m_offset{offset}
	, m_stride{stride}
{
}
#endif

//

tr::graphics_context& tr::vertex_buffer_view::context() const noexcept
{
	return m_context;
}

tr::usize tr::vertex_buffer_view::offset() const noexcept
{
	return m_offset;
}

tr::usize tr::vertex_buffer_view::stride() const noexcept
{
	return m_stride;
}

[[nodiscard]] std::string tr::vertex_buffer_view::label() const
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

unsigned int tr::vertex_buffer_view::gl_buffer() const noexcept
{
	return m_buffer;
}

tr::internal::graphics_object_id tr::vertex_buffer_view::id() const noexcept
{
	return m_id;
}

#ifdef TR_ENABLE_CHECKED_GRAPHICS
std::span<const tr::vertex_attribute> tr::vertex_buffer_view::vertex_attributes() const noexcept
{
	return m_vertex_attributes;
}
#endif