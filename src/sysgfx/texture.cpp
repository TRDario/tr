/// @file
/// @brief Implements texture.hpp.

#include "internal/opengl_definitions.hpp"
#include "internal/opengl_texture_format.hpp"
#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/mutable_texture_view.hpp>
#include <tr/sysgfx/sub_bitmap.hpp>
#include <tr/sysgfx/texture.hpp>
#include <tr/sysgfx/texture_view.hpp>
#include <tr/utility/math.hpp>
#include <tr/utility/out_handle.hpp>

//

tr::texture::texture(graphics_context& context, std::string_view label) noexcept
	: m_texture{gl_texture_deleter{context}}
	, m_format{pixel_format::rgba32}
	, m_size{0, 0}
{
	if (!label.empty()) {
		set_label(label);
	}
}

tr::texture::texture(graphics_context& context, unsigned int handle, pixel_format format, glm::ivec2 size) noexcept
	: m_texture{handle, gl_texture_deleter{context}}
	, m_format{format}
	, m_size{size}
{
}

tr::texture::texture(graphics_context& context, glm::ivec2 size, pixel_format format, std::string_view label)
	: texture{context, label}
{
	if (size.x > 0 && size.y > 0) {
		allocate(size, format);
	}
}

tr::texture::texture(graphics_context& context, glm::ivec2 size, std::string_view label)
	: texture{context, size, pixel_format::rgba32, label}
{
}

tr::texture::texture(graphics_context& context, sub_bitmap bitmap, std::optional<pixel_format> format, std::string_view label)
	: texture{context, bitmap.size(), format.value_or(bitmap.format()), label}
{
	set_region(glm::ivec2{0, 0}, bitmap);
}

tr::texture::texture(graphics_context& context, sub_bitmap bitmap, std::string_view label)
	: texture{context, bitmap, std::nullopt, label}
{
}

tr::texture::texture(texture&& rhs) noexcept
	: m_texture{std::move(rhs.m_texture)}
	, m_format{rhs.m_format}
	, m_size{std::exchange(rhs.m_size, glm::ivec2{0, 0})}
{
}

void tr::texture::gl_texture_deleter::operator()(unsigned int handle) const noexcept
{
	context->gl().delete_textures(1, &handle);
}

//

tr::mutable_texture_view tr::texture::view() noexcept
{
	return mutable_texture_view{gl_texture(), m_format};
}

tr::texture_view tr::texture::view() const noexcept
{
	return texture_view{gl_texture()};
}

tr::texture::operator tr::mutable_texture_view() noexcept
{
	return mutable_texture_view{gl_texture(), m_format};
}

tr::texture::operator tr::texture_view() const noexcept
{
	return texture_view{gl_texture()};
}

//

tr::texture tr::texture::allocate(glm::ivec2 size, pixel_format format)
{
	TR_ASSERT(size.x > 0 && size.y > 0, "Tried to allocate a texture with an invalid size of {}x{}.", size.x, size.y);

	graphics_context& context{this->context()};
	const internal::opengl& gl{context.gl()};

	unsigned int old_gl_texture;
	pixel_format old_format;
	glm::ivec2 old_size;
	if (!empty()) {
		old_gl_texture = m_texture.release();
		old_format = m_format;
		old_size = m_size;

		unsigned int new_gl_texture;
		gl.create_textures(GL_TEXTURE_2D, 1, &new_gl_texture);

		int min_filter;
		gl.get_texture_parameter_iv(old_gl_texture, GL_TEXTURE_MIN_FILTER, &min_filter);
		gl.set_texture_parameter_i(new_gl_texture, GL_TEXTURE_MIN_FILTER, min_filter);

		int mag_filter;
		gl.get_texture_parameter_iv(old_gl_texture, GL_TEXTURE_MAG_FILTER, &mag_filter);
		gl.set_texture_parameter_i(new_gl_texture, GL_TEXTURE_MAG_FILTER, mag_filter);

		int wrap;
		gl.get_texture_parameter_iv(old_gl_texture, GL_TEXTURE_WRAP_S, &wrap);
		gl.set_texture_parameter_i(new_gl_texture, GL_TEXTURE_WRAP_S, wrap);
		gl.set_texture_parameter_i(new_gl_texture, GL_TEXTURE_WRAP_T, wrap);
		gl.set_texture_parameter_i(new_gl_texture, GL_TEXTURE_WRAP_R, wrap);

		rgba<float> border_color;
		gl.get_texture_parameter_fv(old_gl_texture, GL_TEXTURE_BORDER_COLOR, &border_color.r);
		gl.set_texture_parameter_fv(new_gl_texture, GL_TEXTURE_BORDER_COLOR, &border_color.r);

		int label_length;
		gl.get_object_label(GL_TEXTURE, old_gl_texture, 0, &label_length, nullptr);
		if (label_length > 0) {
			std::string label(label_length, '\0');
			gl.get_object_label(GL_TEXTURE, old_gl_texture, label_length, &label_length, label.data());
			gl.set_object_label(GL_TEXTURE, new_gl_texture, static_cast<int>(label.size()), label.data());
			gl.set_object_label(GL_TEXTURE, old_gl_texture, 0, nullptr);
		}

		m_texture.reset(new_gl_texture);
	}
	else {
		if (!m_texture) {
			gl.create_textures(GL_TEXTURE_2D, 1, out_handle{m_texture});
		}
		old_gl_texture = 0;
		old_format = {};
		old_size = {};
	}

	gl.allocate_2d_texture_storage(m_texture.get(), 1, internal::opengl_texture_format(format), size.x, size.y);
	if (gl.get_error() == GL_OUT_OF_MEMORY) {
		m_texture.reset(old_gl_texture);
		throw out_of_memory{"allocation of texture {}", *this};
	}
	m_format = format;
	m_size = size;

	return texture{context, old_gl_texture, old_format, old_size};
}

void tr::texture::set_filtering(texture_filter min_filter, texture_filter mag_filter) noexcept
{
	const unsigned int gl_texture{this->gl_texture()};
	const internal::opengl& gl{context().gl()};
	gl.set_texture_parameter_i(gl_texture, GL_TEXTURE_MIN_FILTER, std::to_underlying(min_filter));
	gl.set_texture_parameter_i(gl_texture, GL_TEXTURE_MAG_FILTER, std::to_underlying(mag_filter));
}

void tr::texture::set_wrap(wrap wrap) noexcept
{
	const unsigned int gl_texture{this->gl_texture()};
	const internal::opengl& gl{context().gl()};
	gl.set_texture_parameter_i(gl_texture, GL_TEXTURE_WRAP_S, std::to_underlying(wrap));
	gl.set_texture_parameter_i(gl_texture, GL_TEXTURE_WRAP_T, std::to_underlying(wrap));
	gl.set_texture_parameter_i(gl_texture, GL_TEXTURE_WRAP_R, std::to_underlying(wrap));
}

void tr::texture::set_border_color(rgba<float> color) noexcept
{
	context().gl().set_texture_parameter_fv(gl_texture(), GL_TEXTURE_BORDER_COLOR, &color.r);
}

void tr::texture::clear(rgba<float> color) noexcept
{
	if (empty()) {
		return;
	}

	context().gl().clear_texture_image(m_texture.get(), 0, GL_RGBA, GL_FLOAT, &color);
}

void tr::texture::clear_region(rectangle<int> region, rgba<float> color) noexcept
{
	region = region.canonical();

	TR_ASSERT(rectangle{size()}.contains(region),
			  "Tried to clear out-of-bounds region from ({}, {}) to ({}, {}) in texture {} of size {}x{}.", region.tl.x, region.tl.y,
			  region.tl.x + region.size.x, region.tl.y + region.size.y, *this, size().x, size().y);

	if (region.size.x == 0 || region.size.y == 0) {
		return;
	}

	context().gl().clear_texture_sub_image(m_texture.get(), 0, region.tl.x, region.tl.y, 0, region.size.x, region.size.y, 1, GL_RGBA,
										   GL_FLOAT, &color);
}

void tr::texture::copy_region(glm::ivec2 tl, texture_view source, rectangle<int> region) noexcept
{
	region = region.canonical();

	TR_ASSERT(!source.empty(), "Tried to copy a region from an empty texture view.");
	TR_ASSERT(rectangle{size()}.contains(rectangle<int>{tl, region.size}),
			  "Tried to copy to out-of-bounds region from ({}, {}) to ({}, {}) of texture {} of size {}x{}.", tl.x, tl.y,
			  tl.x + region.size.x, tl.y + region.size.y, *this, size().x, size().y);

	if (region.size.x == 0 || region.size.y == 0) {
		return;
	}

	context().gl().copy_image_sub_data(source.gl_texture(), GL_TEXTURE_2D, 0, region.tl.x, region.tl.y, 0, m_texture.get(), GL_TEXTURE_2D,
									   0, tl.x, tl.y, 0, region.size.x, region.size.y, 1);
}

void tr::texture::set_region(glm::ivec2 tl, sub_bitmap bitmap) noexcept
{
	if (bitmap.empty()) {
		return;
	}

	TR_ASSERT(rectangle{size()}.contains(rectangle{tl, bitmap.size()}),
			  "Tried to set out-of-bounds region from ({}, {}) to ({}, {}) in a texture with size {}x{}.", tl.x, tl.y,
			  tl.x + bitmap.size().x, tl.y + bitmap.size().y, m_size.x, m_size.y);

	const internal::opengl& gl{context().gl()};
	gl.set_pixel_store_i(GL_UNPACK_ALIGNMENT, 1);
	gl.set_pixel_store_i(GL_UNPACK_ROW_LENGTH, bitmap.pitch() / pixel_bytes(bitmap.format()));
	gl.set_2d_texture_sub_image(m_texture.get(), 0, tl.x, tl.y, bitmap.size().x, bitmap.size().y,
								internal::opengl_texture_format_layout(bitmap.format()),
								internal::opengl_texture_format_type(bitmap.format()), bitmap.data());
}

void tr::texture::set_label(std::string_view label) noexcept
{
	context().gl().set_object_label(GL_TEXTURE, gl_texture(), static_cast<int>(label.size()), label.data());
}

//

tr::graphics_context& tr::texture::context() const noexcept
{
	return m_texture.get_deleter().context;
}

bool tr::texture::empty() const noexcept
{
	return m_size.x <= 0;
}

glm::ivec2 tr::texture::size() const noexcept
{
	return m_size;
}

tr::pixel_format tr::texture::format() const noexcept
{
	return m_format;
}

std::string tr::texture::label() const
{
	const unsigned int gl_texture{this->gl_texture()};
	const internal::opengl& gl{context().gl()};
	int label_length;
	gl.get_object_label(GL_TEXTURE, gl_texture, 0, &label_length, nullptr);
	if (label_length > 0) {
		std::string label_string(label_length, '\0');
		gl.get_object_label(GL_TEXTURE, gl_texture, label_length + 1, nullptr, label_string.data());
		return label_string;
	}
	else {
		return "<unnamed>";
	}
}

unsigned int tr::texture::gl_texture() const noexcept
{
	if (!m_texture) {
		context().gl().create_textures(GL_TEXTURE_2D, 1, out_handle{m_texture});
	}
	return m_texture.get();
}