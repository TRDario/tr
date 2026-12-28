/// @file
/// @brief Implements texture_target.hpp.

#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/mutable_texture_view.hpp>
#include <tr/sysgfx/sub_bitmap.hpp>
#include <tr/sysgfx/texture_target.hpp>
#include <tr/sysgfx/texture_view.hpp>

//

tr::texture_target::texture_target(graphics_context& context, std::string_view label) noexcept
	: m_texture{context, label.empty() ? std::string{} : std::format("{} - Texture", label)}
	, m_framebuffer{context, label.empty() ? std::string{} : std::format("{} - Framebuffer", label)}
{
}

tr::texture_target::texture_target(graphics_context& context, glm::ivec2 size, pixel_format format, std::string_view label)
	: m_texture{context, size, format, label.empty() ? std::string{} : std::format("{} - Texture", label)}
	, m_framebuffer{context, label.empty() ? std::string{} : std::format("{} - Framebuffer", label)}
{
	m_framebuffer.attach(framebuffer::attachment::color0, m_texture);
}

tr::texture_target::texture_target(graphics_context& context, glm::ivec2 size, std::string_view label)
	: texture_target{context, size, pixel_format::rgba32, label}
{
}

tr::texture_target::texture_target(graphics_context& context, sub_bitmap bitmap, std::optional<pixel_format> format, std::string_view label)
	: m_texture{context, bitmap, format, label.empty() ? std::string{} : std::format("{} - Texture", label)}
	, m_framebuffer{context, label.empty() ? std::string{} : std::format("{} - Framebuffer", label)}
{
	m_framebuffer.attach(framebuffer::attachment::color0, m_texture);
}

tr::texture_target::texture_target(graphics_context& context, sub_bitmap bitmap, std::string_view label)
	: texture_target{context, bitmap, std::nullopt, label}
{
}

//

tr::mutable_texture_view tr::texture_target::view() noexcept
{
	return m_texture;
}

tr::texture_view tr::texture_target::view() const noexcept
{
	return m_texture;
}

tr::render_target tr::texture_target::target() noexcept
{
	TR_ASSERT(!empty(), "Tried to create a render target for an empty texture target.");

	return render_target{m_framebuffer, size()};
}

tr::texture_target::operator tr::mutable_texture_view() noexcept
{
	return view();
}

tr::texture_target::operator tr::texture_view() const noexcept
{
	return view();
}

tr::texture_target::operator tr::render_target() noexcept
{
	return target();
}

//

tr::texture tr::texture_target::allocate(glm::ivec2 size, pixel_format format)
{
	texture old_texture{m_texture.allocate(size, format)};
	m_framebuffer.attach(framebuffer::attachment::color0, m_texture);
	return old_texture;
}

void tr::texture_target::set_filtering(texture_filter min_filter, texture_filter mag_filter) noexcept
{
	m_texture.set_filtering(min_filter, mag_filter);
}

void tr::texture_target::set_wrap(wrap wrap) noexcept
{
	m_texture.set_wrap(wrap);
}

void tr::texture_target::set_border_color(rgba<float> color) noexcept
{
	m_texture.set_border_color(color);
}

void tr::texture_target::clear(rgba<float> color) noexcept
{
	m_texture.clear(color);
}

void tr::texture_target::clear_region(rectangle<int> region, rgba<float> color) noexcept
{
	m_texture.clear_region(region, color);
}

void tr::texture_target::copy_region(glm::ivec2 tl, texture_view src, rectangle<int> region) noexcept
{
	m_texture.copy_region(tl, src, region);
}

void tr::texture_target::set_region(glm::ivec2 tl, sub_bitmap bitmap) noexcept
{
	m_texture.set_region(tl, bitmap);
}

void tr::texture_target::set_label(std::string_view label)
{
	const std::string texture_label{std::format("{} - Texture", label)};
	const std::string framebuffer_label{std::format("{} - Framebuffer", label)};
	m_texture.set_label(texture_label);
	m_framebuffer.set_label(framebuffer_label);
}

//

tr::graphics_context& tr::texture_target::context() const noexcept
{
	return m_texture.context();
}

bool tr::texture_target::empty() const noexcept
{
	return m_texture.empty();
}

glm::ivec2 tr::texture_target::size() const noexcept
{
	return m_texture.size();
}

tr::pixel_format tr::texture_target::format() const noexcept
{
	return m_texture.format();
}

std::string tr::texture_target::label() const
{
	std::string label{m_texture.label()};
	if (label.ends_with(" - Texture")) {
		label.resize(label.size() - 10);
	}
	return label;
}