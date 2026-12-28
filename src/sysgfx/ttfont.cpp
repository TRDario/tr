/// @file
/// @brief Implements ttfont.hpp.

#include "internal/fix_alpha_artifacts.hpp"
#include <SDL3_ttf/SDL_ttf.h>
#include <tr/sysgfx/bitmap.hpp>
#include <tr/sysgfx/ttfont.hpp>

//

tr::ttfont_load_error::ttfont_load_error(std::string_view path, std::string&& details)
	: m_description{std::format("Failed to load TrueType font from '{}'", path)}
	, m_details{std::move(details)}
{
}

std::string_view tr::ttfont_load_error::name() const noexcept
{
	return "TrueType font loading error";
}

std::string_view tr::ttfont_load_error::description() const noexcept
{
	return m_description;
}

std::string_view tr::ttfont_load_error::details() const noexcept
{
	return m_details;
}

//

tr::ttfont_error::ttfont_error(std::string&& description) noexcept
	: m_description{std::move(description)}
	, m_details{SDL_GetError()}
{
}

std::string_view tr::ttfont_error::name() const noexcept
{
	return "TrueType font error";
}

std::string_view tr::ttfont_error::description() const noexcept
{
	return m_description;
}

std::string_view tr::ttfont_error::details() const noexcept
{
	return m_details;
}

//

tr::ttfont_render_error::ttfont_render_error(std::string_view description) noexcept
	: m_description{description}
{
}

std::string_view tr::ttfont_render_error::name() const noexcept
{
	return "TrueType font rendering error";
}

std::string_view tr::ttfont_render_error::description() const noexcept
{
	return m_description;
}

std::string_view tr::ttfont_render_error::details() const noexcept
{
	return std::string_view{};
}

//

tr::ttfont::ttfont(TTF_Font* font) noexcept
	: m_font{font}
{
}

void tr::ttfont::sdl_ttfont_closer::operator()(TTF_Font* font) noexcept
{
	TTF_CloseFont(font);
}

//

void tr::ttfont::resize(float size)
{
	TR_ASSERT(!empty(), "Tried to resize empty font.");
	TR_ASSERT(size > 0, "Requested invalid font size {}.", size);

	if (!TTF_SetFontSize(m_font.get(), size)) {
		throw ttfont_error{"Failed to resize font to size {:.0f}.", size};
	}
}

void tr::ttfont::set_style(ttf_style style) noexcept
{
	TR_ASSERT(!empty(), "Tried to set style of empty font.");

	TTF_SetFontStyle(m_font.get(), std::to_underlying(style));
}

void tr::ttfont::set_outline(int outline)
{
	TR_ASSERT(!empty(), "Tried to set outline of empty font.");

	if (!TTF_SetFontOutline(m_font.get(), outline)) {
		throw ttfont_error{"Failed to set font outline to {}.", outline};
	}
}

//

bool tr::ttfont::empty() const noexcept
{
	return !m_font;
}

int tr::ttfont::ascent() const noexcept
{
	TR_ASSERT(!empty(), "Tried to get ascent of empty font.");

	return TTF_GetFontAscent(m_font.get());
}

int tr::ttfont::descent() const noexcept
{
	TR_ASSERT(!empty(), "Tried to get ascent of empty font.");

	return TTF_GetFontDescent(m_font.get());
}

int tr::ttfont::height() const noexcept
{
	TR_ASSERT(!empty(), "Tried to get ascent of empty font.");

	return TTF_GetFontHeight(m_font.get());
}

int tr::ttfont::line_skip() const noexcept
{
	TR_ASSERT(!empty(), "Tried to get ascent of empty font.");

	return TTF_GetFontLineSkip(m_font.get());
}

bool tr::ttfont::contains(u32 glyph) const noexcept
{
	TR_ASSERT(!empty(), "Tried to check whether an empty font contains a glyph.");

	return TTF_FontHasGlyph(m_font.get(), glyph);
}

tr::glyph_metrics tr::ttfont::metrics(u32 glyph)
{
	TR_ASSERT(!empty(), "Tried to get the metrics of a glyph in an empty font.");

	glyph_metrics metrics{};
	if (!TTF_GetGlyphMetrics(m_font.get(), glyph, &metrics.min.x, &metrics.max.x, &metrics.min.y, &metrics.max.y, &metrics.advance)) {
		throw ttfont_error{"Failed to get glyph metrics."};
	}
	return metrics;
}

int tr::ttfont::kerning(u32 prev_glyph, u32 next_glyph)
{
	TR_ASSERT(!empty(), "Tried to get the kerning between two glyphs in an empty font.");

	int kerning{};
	if (!TTF_GetGlyphKerning(m_font.get(), prev_glyph, next_glyph, &kerning)) {
		throw ttfont_error{"Failed to get glyph kerning."};
	}
	return kerning;
}

TTF_Font* tr::ttfont::sdl_font() const noexcept
{
	return m_font.get();
}

//

tr::ttf_measure_result tr::ttfont::measure_text(std::string_view text, int max_w) const
{
	TR_ASSERT(!empty(), "Tried to measure text using an empty font.");

	ttf_measure_result result{};
	usize length{};
	if (!TTF_MeasureString(m_font.get(), text.data(), text.size(), max_w, &result.size, &length)) {
		throw ttfont_error{"Failed to measure text '{}'.", text};
	}
	result.text = std::string_view{text.begin(), text.begin() + length};
	return result;
}

glm::ivec2 tr::ttfont::text_size(std::string_view text, int max_w) const
{
	TR_ASSERT(!empty(), "Tried to measure text size using an empty font.");

	glm::ivec2 size{};
	if (!TTF_GetStringSizeWrapped(m_font.get(), text.data(), text.size(), max_w, &size.x, &size.y)) {
		throw ttfont_error{"Failed to get size of text '{}'.", text};
	}
	return size;
}

tr::bitmap tr::ttfont::render(u32 glyph, rgba<u8> color) const
{
	TR_ASSERT(!empty(), "Tried to render a glyph using an empty font.");

	bitmap rendered{TTF_RenderGlyph_Blended(m_font.get(), glyph, std::bit_cast<SDL_Color>(color))};
	if (rendered.empty()) {
		throw ttfont_render_error{SDL_GetError()};
	}
	return rendered;
}

tr::bitmap tr::ttfont::render(std::string_view text, int max_w, halign align, rgba<u8> color) const
{
	TR_ASSERT(!empty(), "Tried to render text '{}' using an empty font.", text);

	if (text.empty()) {
		return bitmap{};
	}

	TTF_SetFontWrapAlignment(m_font.get(), static_cast<TTF_HorizontalAlignment>(align));
	bitmap rendered{TTF_RenderText_Blended_Wrapped(m_font.get(), text.data(), text.size(), std::bit_cast<SDL_Color>(color), max_w)};
	if (rendered.empty()) {
		throw ttfont_render_error{SDL_GetError()};
	}
	internal::fix_alpha_artifacts(rendered, color.a);
	return rendered;
}

//

tr::ttfont tr::load_embedded_ttfont(std::span<const std::byte> data, float size)
{
	ttfont font{TTF_OpenFontIO(SDL_IOFromConstMem(data.data(), data.size()), true, size)};
	if (font.empty()) {
		throw ttfont_load_error{"(Embedded)", SDL_GetError()};
	}
	return font;
}

tr::ttfont tr::load_ttfont_file(const std::filesystem::path& path, float size)
{
	if (!exists(path)) {
		throw ttfont_load_error{path.string(), "File not found."};
	}

	ttfont font{TTF_OpenFont(TR_PATH_CSTR(path), size)};
	if (font.empty()) {
		throw ttfont_load_error{path.string(), SDL_GetError()};
	}
	return font;
}

//

std::vector<std::string_view> tr::split_into_lines(std::string_view string)
{
	std::vector<std::string_view> lines;
	std::string_view::iterator start{string.begin()};
	std::string_view::iterator end{std::find(start, string.end(), '\n')};
	while (end != string.end()) {
		lines.push_back({start, end});
		start = end + 1;
		end = std::find(start, string.end(), '\n');
	}
	lines.push_back({start, end});
	return lines;
}

std::vector<std::string_view> tr::break_overlong_lines(std::vector<std::string_view>&& lines, const ttfont& font, int max_w)
{
	TR_ASSERT(!font.empty(), "Tried to break overlong lines according to an empty font.");

	for (std::vector<std::string_view>::iterator line_it = lines.begin(); line_it != lines.end(); ++line_it) {
		if (line_it->empty()) {
			continue;
		}

		const tr::ttf_measure_result measure{font.measure_text(*line_it, max_w)};
		if (measure.text != std::string_view{*line_it}) {
			usize last_ws{std::string_view{line_it->begin(), line_it->begin() + measure.text.size() + 1}.find_last_of(" \t")};
			if (last_ws != std::string_view::npos) {
				line_it = std::prev(lines.emplace(std::next(line_it), line_it->begin() + last_ws + 1, line_it->end()));
				*line_it = line_it->substr(0, last_ws);
			}
			else {
				const usize size{std::max(measure.text.size(), 1uz)};
				line_it = std::prev(lines.emplace(std::next(line_it), line_it->begin() + size, line_it->end()));
				*line_it = line_it->substr(0, size);
			}
		}
	}
	return std::move(lines);
}

std::vector<std::string_view> tr::split_into_lines(std::string_view string, const ttfont& font, int max_w)
{
	TR_ASSERT(!font.empty(), "Tried to split lines according to an empty font.");

	return break_overlong_lines(split_into_lines(string), font, max_w);
}