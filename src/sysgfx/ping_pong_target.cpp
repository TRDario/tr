/// @file
/// @brief Implements ping_pong_target.hpp.

#include <tr/sysgfx/mutable_texture_view.hpp>
#include <tr/sysgfx/ping_pong_target.hpp>
#include <tr/sysgfx/render_target.hpp>
#include <tr/sysgfx/texture_view.hpp>

//

tr::ping_pong_target::ping_pong_target(graphics_context& context, std::string_view label) noexcept
	: m_targets{texture_target{context, label.empty() ? std::string{} : std::format("{} - Target 0", label)},
				texture_target{context, label.empty() ? std::string{} : std::format("{} - Target 1", label)}}
	, m_source_index{0}
{
}

tr::ping_pong_target::ping_pong_target(graphics_context& context, glm::ivec2 size, pixel_format format, std::string_view label)
	: m_targets{texture_target{context, size, format, label.empty() ? std::string{} : std::format("{} - Target 0", label)},
				texture_target{context, size, format, label.empty() ? std::string{} : std::format("{} - Target 1", label)}}
	, m_source_index{0}
{
}

tr::ping_pong_target::ping_pong_target(graphics_context& context, glm::ivec2 size, std::string_view label)
	: ping_pong_target{context, size, pixel_format::rgba32, label}
{
}

//

tr::mutable_texture_view tr::ping_pong_target::source() noexcept
{
	return m_targets[m_source_index];
}

tr::texture_view tr::ping_pong_target::source() const noexcept
{
	return m_targets[m_source_index];
}

tr::render_target tr::ping_pong_target::destination() noexcept
{
	TR_ASSERT(!empty(), "Tried to create a render target for an empty ping-pong target.");

	return m_targets[1 - m_source_index];
}

//

void tr::ping_pong_target::allocate(glm::ivec2 size, pixel_format format)
{
	for (texture_target& target : m_targets) {
		target.allocate(size, format);
	}
}

void tr::ping_pong_target::set_filtering(texture_filter min_filter, texture_filter mag_filter) noexcept
{
	for (texture_target& target : m_targets) {
		target.set_filtering(min_filter, mag_filter);
	}
}

void tr::ping_pong_target::set_wrap(wrap wrap) noexcept
{
	for (texture_target& target : m_targets) {
		target.set_wrap(wrap);
	}
}

void tr::ping_pong_target::set_border_color(rgba<float> color) noexcept
{
	for (texture_target& target : m_targets) {
		target.set_border_color(color);
	}
}

void tr::ping_pong_target::clear_destination(rgba<float> color) noexcept
{
	m_targets[1 - m_source_index].clear(color);
}

void tr::ping_pong_target::swap() noexcept
{
	m_source_index = (m_source_index + 1) % 2;
}

void tr::ping_pong_target::set_label(std::string_view label)
{
	// <NAME> - Target 0
	std::string buffer{std::format("{} - Target 0", label)};
	m_targets[0].set_label(buffer);

	// <NAME> - Target 1
	buffer.back() = '1';
	m_targets[1].set_label(buffer);
}

//

tr::graphics_context& tr::ping_pong_target::context() const noexcept
{
	return m_targets[0].context();
}

bool tr::ping_pong_target::empty() const noexcept
{
	return m_targets[0].empty();
}

glm::ivec2 tr::ping_pong_target::size() const noexcept
{
	return m_targets[0].size();
}

tr::pixel_format tr::ping_pong_target::format() const noexcept
{
	return m_targets[0].format();
}

std::string tr::ping_pong_target::label() const
{
	std::string label{m_targets[0].label()};
	if (label.ends_with(" - Target 0")) {
		label.resize(label.size() - 11);
	}
	return label;
}