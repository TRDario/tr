/// @file
/// @brief Implements basic_graphics_buffer.hpp.

#include "internal/checked_graphics_assert.hpp"
#include "internal/opengl_definitions.hpp"
#include <tr/sysgfx/basic_graphics_buffer.hpp>
#include <tr/sysgfx/graphics_buffer_map.hpp>
#include <tr/sysgfx/graphics_buffer_view.hpp>
#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/sized_graphics_buffer_view.hpp>
#include <tr/sysgfx/vertex_buffer_view.hpp>
#include <tr/utility/out_handle.hpp>

//

tr::basic_graphics_buffer::basic_graphics_buffer(graphics_context& context, std::string_view label) noexcept
	: m_buffer{gl_buffer_object_deleter{context}}
	, m_size{0}
{
	context.gl().create_buffers(1, out_handle{m_buffer});
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	context.registry().register_id(m_buffer.get_deleter().id.get(), internal::graphics_object_type::buffer);
#endif
	if (!label.empty()) {
		set_label(label);
	}
}

tr::basic_graphics_buffer::basic_graphics_buffer(basic_graphics_buffer&& rhs) noexcept
	: m_buffer{std::move(rhs.m_buffer)}
	, m_size{std::exchange(rhs.m_size, 0)}
{
}

tr::basic_graphics_buffer& tr::basic_graphics_buffer::operator=(basic_graphics_buffer&& rhs) noexcept
{
	TR_ASSERT(!mapped(), "Tried to move a graphics buffer in a way that would have destroyed mapped graphics buffer {}.", *this);

	m_buffer = std::move(rhs.m_buffer);
	m_size = std::exchange(rhs.m_size, 0);
	return *this;
}

void tr::basic_graphics_buffer::gl_buffer_object_deleter::operator()(unsigned int buffer) const noexcept
{
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	context->registry().unregister_id(id.get());
#endif
	context->gl().delete_buffers(1, &buffer);
}

tr::basic_graphics_buffer::~basic_graphics_buffer() noexcept
{
	TR_ASSERT(!mapped(), "Tried to destroy mapped graphics buffer {}.", *this);
}

//

tr::basic_graphics_buffer::operator tr::graphics_buffer_view() const noexcept
{
	return graphics_buffer_view{context(), gl_buffer(), id()};
}

tr::basic_graphics_buffer::operator tr::sized_graphics_buffer_view() const noexcept
{
	return sized_graphics_buffer_view{context(), gl_buffer(), id(), m_size};
}

tr::vertex_buffer_view tr::basic_graphics_buffer::vertex_buffer_view(usize offset, usize stride) const noexcept
{
	TR_ASSERT(offset < m_size, "Tried to create a vertex buffer view with a starting offset of {} in graphics buffer {} of size {}.",
			  offset, *this, m_size);

#ifdef TR_ENABLE_CHECKED_GRAPHICS
	return tr::vertex_buffer_view{context(), gl_buffer(), id(), static_cast<u32>(offset), static_cast<u32>(stride), {}};
#else
	return tr::vertex_buffer_view{context(), gl_buffer(), id(), static_cast<u32>(offset), static_cast<u32>(stride)};
#endif
}

tr::vertex_buffer_view tr::basic_graphics_buffer::vertex_buffer_view(
	usize offset, usize stride, [[maybe_unused]] std::span<const vertex_attribute> attributes) const noexcept
{
	TR_ASSERT(offset < m_size, "Tried to create a vertex buffer view with a starting offset of {} in graphics buffer {} of size {}.",
			  offset, *this, m_size);

#ifdef TR_ENABLE_CHECKED_GRAPHICS
	return tr::vertex_buffer_view{context(), gl_buffer(), id(), static_cast<u32>(offset), static_cast<u32>(stride), attributes};
#else
	return tr::vertex_buffer_view{context(), gl_buffer(), id(), static_cast<u32>(offset), static_cast<u32>(stride)};
#endif
}

//

void tr::basic_graphics_buffer::allocate(usize size, graphics_buffer_storage_attribute attributes)
{
	TR_ASSERT(!mapped(), "Tried to allocate storage for mapped graphics buffer.", *this);

	if (size == 0) {
		m_buffer.reset();
		m_size = 0;
		return;
	}

	const internal::opengl& gl{context().gl()};
	if (m_size != 0) {
		unsigned int buffer{};
		gl.create_buffers(1, &buffer);
		gl.allocate_buffer_storage(buffer, static_cast<std::intptr_t>(size), nullptr, std::to_underlying(attributes));
		if (gl.get_error() == GL_OUT_OF_MEMORY) {
			gl.delete_buffers(1, &buffer);
			throw out_of_memory{"allocation of buffer {}", *this};
		}

		int label_length;
		gl.get_object_label(GL_BUFFER, m_buffer.get(), 0, &label_length, nullptr);
		if (label_length > 0) {
			std::string label(label_length, '\0');
			gl.get_object_label(GL_BUFFER, m_buffer.get(), label_length, &label_length, label.data());
			gl.set_object_label(GL_BUFFER, buffer, static_cast<int>(label.size()), label.data());
			gl.set_object_label(GL_BUFFER, m_buffer.get(), 0, nullptr);
		}

		m_buffer.reset(buffer);
	}
	else {
		gl.allocate_buffer_storage(gl_buffer(), static_cast<std::intptr_t>(size), nullptr, std::to_underlying(attributes));
		if (gl.get_error() == GL_OUT_OF_MEMORY) {
			throw out_of_memory{"allocation of buffer {}", *this};
		}
	}
	m_size = size;
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	m_storage_attributes = attributes;
#endif
}

void tr::basic_graphics_buffer::upload(std::span<const std::byte> data, graphics_buffer_storage_attribute attributes)
{
	TR_ASSERT(!mapped(), "Tried to allocate storage for mapped graphics buffer {}.", *this);

	if (data.empty()) {
		m_buffer.reset();
		m_size = 0;
		return;
	}

	const internal::opengl& gl{context().gl()};
	if (m_size != 0) {
		unsigned int buffer{};
		gl.create_buffers(1, &buffer);
		gl.allocate_buffer_storage(buffer, static_cast<std::intptr_t>(data.size()), data.data(), std::to_underlying(attributes));
		if (gl.get_error() == GL_OUT_OF_MEMORY) {
			gl.delete_buffers(1, &buffer);
			throw out_of_memory{"allocation of buffer {}", *this};
		}

		int label_length;
		gl.get_object_label(GL_BUFFER, m_buffer.get(), 0, &label_length, nullptr);
		if (label_length > 0) {
			std::string label(label_length, '\0');
			gl.get_object_label(GL_BUFFER, m_buffer.get(), label_length, &label_length, label.data());
			gl.set_object_label(GL_BUFFER, buffer, static_cast<int>(label.size()), label.data());
			gl.set_object_label(GL_BUFFER, m_buffer.get(), 0, nullptr);
		}

		m_buffer.reset(buffer);
	}
	else {
		gl.allocate_buffer_storage(gl_buffer(), static_cast<std::intptr_t>(data.size()), data.data(), std::to_underlying(attributes));
		if (gl.get_error() == GL_OUT_OF_MEMORY) {
			throw out_of_memory{"allocation of graphics buffer {}", *this};
		}
	}
	m_size = data.size();
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	m_storage_attributes = attributes;
#endif
}

void tr::basic_graphics_buffer::invalidate() noexcept
{
	TR_ASSERT(!mapped(), "Tried to invalidate mapped graphics buffer {}.", *this);

	if (empty()) {
		return;
	}

	context().gl().invalidate_buffer_data(m_buffer.get());
}

void tr::basic_graphics_buffer::upload_region(usize offset, std::span<const std::byte> data) noexcept
{
	TR_ASSERT(!mapped(), "Tried to upload region of mapped graphics buffer {}.", *this);
	TR_ASSERT(offset + data.size() <= m_size, "Tried to upload to region from {} to {} in graphics buffer {} of size {}.", offset,
			  offset + data.size(), *this, m_size);

	if (data.empty()) {
		return;
	}

	context().gl().set_buffer_sub_data(m_buffer.get(), static_cast<std::intptr_t>(offset), static_cast<std::intptr_t>(data.size()),
									   data.data());
}

tr::graphics_buffer_map<std::byte> tr::basic_graphics_buffer::map(graphics_buffer_map_attribute attributes)
{
	TR_ASSERT(!empty(), "Tried to map empty graphics buffer {}.", *this);
	TR_ASSERT(!mapped(), "Tried to map already-mapped graphics buffer {}.", *this);
	TR_CHECKED_GRAPHICS_ASSERT((std::to_underlying(m_storage_attributes) & std::to_underlying(attributes)) ==
								   std::to_underlying(attributes),
							   "Tried to map graphics buffer {} with attributes incompatible with the buffer's storage.", *this);

	graphics_context& context{this->context()};
	const internal::opengl& gl{context.gl()};
	void* const map_pointer{gl.map_buffer_range(m_buffer.get(), 0, static_cast<std::intptr_t>(m_size), std::to_underlying(attributes))};
	if (gl.get_error() == GL_OUT_OF_MEMORY) {
		throw out_of_memory{"mapping of buffer {}", *this};
	}
	return graphics_buffer_map<std::byte>{context, m_buffer.get(), std::span{static_cast<std::byte*>(map_pointer), m_size}};
}

tr::graphics_buffer_map<std::byte> tr::basic_graphics_buffer::map_region(usize offset, usize size, graphics_buffer_map_attribute attributes)
{
	TR_ASSERT(!empty(), "Tried to map region of graphics buffer {}.", *this);
	TR_ASSERT(size > 0, "Tried to map empty region of graphics buffer {}.", *this);
	TR_ASSERT(offset + size <= m_size, "Tried to map region from {} to {} in graphics buffer {} of size {}.", offset, offset + size, *this,
			  m_size);
	TR_ASSERT(!mapped(), "Tried to map region of already-mapped graphics buffer {}.", *this);
	TR_CHECKED_GRAPHICS_ASSERT((std::to_underlying(m_storage_attributes) & std::to_underlying(attributes)) ==
								   std::to_underlying(attributes),
							   "Tried to map graphics buffer {} with attributes incompatible with the buffer's storage.", *this);

	graphics_context& context{this->context()};
	const internal::opengl& gl{context.gl()};
	void* const map_pointer{gl.map_buffer_range(m_buffer.get(), static_cast<std::intptr_t>(offset), static_cast<std::intptr_t>(size),
												std::to_underlying(attributes))};
	if (!map_pointer) {
		throw out_of_memory{"mapping of graphics buffer {}", *this};
	}
	return graphics_buffer_map<std::byte>{context, m_buffer.get(), std::span{static_cast<std::byte*>(map_pointer), size}};
}

void tr::basic_graphics_buffer::set_label(std::string_view label) noexcept
{
	context().gl().set_object_label(GL_BUFFER, gl_buffer(), static_cast<int>(label.size()), label.data());
}

//

tr::graphics_context& tr::basic_graphics_buffer::context() const noexcept
{
	return *m_buffer.get_deleter().context;
}

bool tr::basic_graphics_buffer::empty() const noexcept
{
	return m_size == 0;
}

tr::usize tr::basic_graphics_buffer::size() const noexcept
{
	return m_size;
}

bool tr::basic_graphics_buffer::mapped() const noexcept
{
	if (empty()) {
		return false;
	}

	int mapped;
	context().gl().get_buffer_parameter_iv(m_buffer.get(), GL_BUFFER_MAPPED, &mapped);
	return mapped;
}

std::string tr::basic_graphics_buffer::label() const
{
	const unsigned int gl_buffer{this->gl_buffer()};
	const internal::opengl& gl{context().gl()};

	int label_length;
	gl.get_object_label(GL_BUFFER, gl_buffer, 0, &label_length, nullptr);
	if (label_length > 0) {
		std::string label_string(label_length, '\0');
		gl.get_object_label(GL_BUFFER, gl_buffer, label_length + 1, nullptr, label_string.data());
		return label_string;
	}
	else {
		return "<unnamed>";
	}
}

unsigned int tr::basic_graphics_buffer::gl_buffer() const noexcept
{
	if (!m_buffer) {
		context().gl().create_buffers(1, out_handle{m_buffer});
	}
	return m_buffer.get();
}

tr::internal::graphics_object_id tr::basic_graphics_buffer::id() const noexcept
{
	unique_handle<internal::graphics_object_id, internal::graphics_object_id::invalid>& id_handle{m_buffer.get_deleter().id};
	if (!id_handle) {
		id_handle.reset(internal::generate_graphics_object_id());
#ifdef TR_ENABLE_CHECKED_GRAPHICS
		context().registry().register_id(id_handle.get(), internal::graphics_object_type::buffer);
#endif
	}
	return id_handle.get();
}