/// @file
/// @brief Implements vertex_array.hpp.

#include "internal/opengl_definitions.hpp"
#include <tr/sysgfx/graphics_buffer_view.hpp>
#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/vertex_array.hpp>
#include <tr/sysgfx/vertex_buffer_view.hpp>
#include <tr/utility/out_handle.hpp>

//

tr::vertex_array::gl_vertex_array_object_deleter::gl_vertex_array_object_deleter(graphics_context& context) noexcept
	: context{context}
	, id{internal::generate_graphics_object_id()}
{
}

tr::vertex_array::vertex_array(graphics_context& context, std::span<const vertex_binding> bindings, std::string_view label)
	: m_vertex_array{gl_vertex_array_object_deleter{context}}
	, m_slots{bindings.size()}
	, m_index_buffer_id{internal::graphics_object_id::invalid}
{
	const internal::opengl& gl{context.gl()};
	gl.create_vertex_arrays(1, out_handle{m_vertex_array});
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	context.registry().register_id(id(), internal::graphics_object_type::vertex_array);
#endif
	if (!label.empty()) {
		set_label(label);
	}

	unsigned int attr_id{0};
	for (int binding_id = 0; binding_id < static_cast<int>(bindings.size()); ++binding_id) {
		const vertex_binding& binding{bindings.begin()[binding_id]};

		gl.set_vertex_array_binding_divisor(m_vertex_array.get(), binding_id, binding.divisor);
		unsigned int offset{0};
		for (const vertex_attribute& attribute : binding.attributes) {
			TR_ASSERT(attribute.type != vertex_attribute_type::unknown, "Tried to construct vertex array {} with invalid attribute '{}'.",
					  *this, attribute);

			gl.set_vertex_array_attribute_format(m_vertex_array.get(), attr_id, attribute.elements, std::to_underlying(attribute.type),
												 attribute.normalized, offset);
			gl.enable_vertex_array_attribute(m_vertex_array.get(), attr_id);
			gl.set_vertex_array_attribute_binding(m_vertex_array.get(), attr_id++, binding_id);

			switch (attribute.type) {
			case vertex_attribute_type::i8:
			case vertex_attribute_type::u8:
				offset += attribute.elements;
				break;
			case vertex_attribute_type::i16:
			case vertex_attribute_type::u16:
				offset += 2 * attribute.elements;
				break;
			case vertex_attribute_type::i32:
			case vertex_attribute_type::u32:
			case vertex_attribute_type::f32:
				offset += 4 * attribute.elements;
				break;
			default:
				TR_UNREACHABLE;
			}
		}

#ifdef TR_ENABLE_CHECKED_GRAPHICS
		m_slots[binding_id].binding = binding;
#endif
	}
}

void tr::vertex_array::gl_vertex_array_object_deleter::operator()(unsigned int handle) const noexcept
{
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	context->registry().unregister_id(id.get());
#endif
	context->gl().delete_vertex_arrays(1, &handle);
}

//

void tr::vertex_array::set_vertex_buffer(usize slot_index, vertex_buffer_view buffer) noexcept
{
	TR_ASSERT(!empty(), "Tried to set vertex buffer {} to slot {} an empty vertex array.", buffer, slot_index);
	TR_ASSERT(&buffer.context() == &context(),
			  "Tried to set vertex buffer {} to slot {} of vertex array {} despite them not being on the same graphics context.", buffer,
			  slot_index, *this);
	TR_ASSERT(slot_index < m_slots.size(), "Tried to set vertex buffer {} to slot {} of vertex array {} with {} slots.", buffer, slot_index,
			  *this, m_slots.size());

	slot& slot{m_slots[slot_index]};

#ifdef TR_ENABLE_CHECKED_GRAPHICS
	if (!buffer.vertex_attributes().empty()) {
		TR_ASSERT(buffer.vertex_attributes().size() == slot.binding.attributes.size(),
				  "Tried to set vertex buffer {} of a different type from the one in vertex array {} (has {} attributes instead of {}).",
				  buffer, *this, buffer.vertex_attributes().size(), slot.binding.attributes.size());
		for (usize i = 0; i < buffer.vertex_attributes().size(); ++i) {
			const vertex_attribute& lhs{buffer.vertex_attributes().begin()[i]};
			const vertex_attribute& rhs{slot.binding.attributes.begin()[i]};
			TR_ASSERT(lhs.type == rhs.type && lhs.elements == rhs.elements,
					  "Tried to set vertex buffer {} of a type different from than the one in vertex array {} (expected '{}' in attribute "
					  "{}, got '{}').",
					  buffer, *this, rhs, i, lhs);
		}
	}
#endif

	if (const internal::graphics_object_id id{buffer.id()};
		slot.buffer_id != id || slot.buffer_offset != buffer.offset() || slot.buffer_stride != buffer.stride()) {
		TR_LOG_TRACE("gfx", "Setting vertex buffer {} to slot {} of vertex array {}.", buffer, slot_index, *this);
		context().gl().set_vertex_array_vertex_buffer(m_vertex_array.get(), static_cast<unsigned int>(slot_index), buffer.gl_buffer(),
													  static_cast<std::intptr_t>(buffer.offset()), static_cast<int>(buffer.stride()));
		slot.buffer_id = id;
		slot.buffer_offset = buffer.offset();
		slot.buffer_stride = buffer.stride();
	}
}

void tr::vertex_array::set_index_buffer(graphics_buffer_view buffer) noexcept
{
	TR_ASSERT(!empty(), "Tried to set index buffer {} to an empty vertex array.", buffer);
	TR_ASSERT(&buffer.context() == &context(),
			  "Tried to set index buffer {} to vertex array {} despite them not being on the same graphics context.", buffer, *this);

	if (const internal::graphics_object_id id{buffer.id()}; m_index_buffer_id != id) {
		TR_LOG_TRACE("gfx", "Setting index buffer {} to vertex array {}.", buffer, *this);
		context().gl().set_vertex_array_element_buffer(m_vertex_array.get(), buffer.gl_buffer());
		m_index_buffer_id = id;
	}
}

void tr::vertex_array::set_label(std::string_view label) noexcept
{
	TR_ASSERT(!empty(), "Tried to set the label of an empty vertex array.");

	context().gl().set_object_label(GL_VERTEX_ARRAY, m_vertex_array.get(), static_cast<int>(label.size()), label.data());
}

//

bool tr::vertex_array::empty() const noexcept
{
	return !m_vertex_array;
}

tr::graphics_context& tr::vertex_array::context() const noexcept
{
	TR_ASSERT(!empty(), "Tried to get the context of an empty vertex array.");

	return *m_vertex_array.get_deleter().context;
}

std::string tr::vertex_array::label() const
{
	TR_ASSERT(!empty(), "Tried to get the label of an empty vertex array.");

	const internal::opengl& gl{context().gl()};
	int label_length;
	gl.get_object_label(GL_VERTEX_ARRAY, m_vertex_array.get(), 0, &label_length, nullptr);
	if (label_length > 0) {
		std::string label_string(label_length, '\0');
		gl.get_object_label(GL_VERTEX_ARRAY, m_vertex_array.get(), label_length + 1, nullptr, label_string.data());
		return label_string;
	}
	else {
		return "<unnamed>";
	}
}

unsigned int tr::vertex_array::gl_vertex_array() const noexcept
{
	return m_vertex_array.get();
}

tr::internal::graphics_object_id tr::vertex_array::id() const noexcept
{
	return m_vertex_array.get_deleter().id.get();
}