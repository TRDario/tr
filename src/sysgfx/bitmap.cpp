/// @file
/// @brief Implements bitmap.hpp.

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <tr/sysgfx/bitmap.hpp>
#include <tr/sysgfx/pixel_iterator.hpp>
#include <tr/sysgfx/pixel_proxy.hpp>
#include <tr/sysgfx/sub_bitmap.hpp>

//

tr::bitmap_load_error::bitmap_load_error(std::string_view path, std::string&& details)
	: m_description{std::format("Failed to load bitmap from '{}'", path)}
	, m_details{std::move(details)}
{
}

std::string_view tr::bitmap_load_error::name() const noexcept
{
	return "Bitmap loading error";
}

std::string_view tr::bitmap_load_error::description() const noexcept
{
	return m_description;
}

std::string_view tr::bitmap_load_error::details() const noexcept
{
	return m_details;
}

//

tr::bitmap_save_error::bitmap_save_error(std::string_view path, std::string&& details)
	: m_description{std::format("Failed to save bitmap to '{}'", path)}
	, m_details{std::move(details)}
{
}

std::string_view tr::bitmap_save_error::name() const noexcept
{
	return "Bitmap saving error";
}

std::string_view tr::bitmap_save_error::description() const noexcept
{
	return m_description;
}

std::string_view tr::bitmap_save_error::details() const noexcept
{
	return m_details;
}

//

tr::bitmap::bitmap(SDL_Surface* surface) noexcept
	: m_surface{surface}
{
	TR_ASSERT(!surface || (!SDL_ISPIXELFORMAT_FOURCC(surface->format) && !SDL_ISPIXELFORMAT_FLOAT(surface->format) &&
						   !SDL_ISPIXELFORMAT_10BIT(surface->format) &&
						   (!SDL_ISPIXELFORMAT_INDEXED(surface->format) || SDL_PIXELTYPE(surface->format) == SDL_PIXELTYPE_INDEX8) &&
						   !(SDL_ISPIXELFORMAT_ARRAY(surface->format) && SDL_PIXELTYPE(surface->format) >= SDL_PIXELTYPE_ARRAYU16)),
			  "Tried to construct a bitmap with an unsupported pixel format.");
}

tr::bitmap::bitmap(glm::ivec2 size, pixel_format format)
{
	if (size.x <= 0 || size.y <= 0) {
		return;
	}

	SDL_Surface* const surface{SDL_CreateSurface(size.x, size.y, static_cast<SDL_PixelFormat>(format))};
	if (!surface) {
		throw out_of_memory{"bitmap allocation"};
	}
	m_surface.reset(surface);
}

tr::bitmap::bitmap(std::byte* data, int pitch, glm::ivec2 size, pixel_format format)
{
	if (size.x <= 0 || size.y <= 0) {
		return;
	}

	SDL_Surface* const surface{SDL_CreateSurfaceFrom(size.x, size.y, static_cast<SDL_PixelFormat>(format), data, pitch)};
	if (!surface) {
		throw out_of_memory{"bitmap allocation"};
	}
	m_surface.reset(surface);
}

tr::bitmap::bitmap(const bitmap& bitmap, pixel_format format)
{
	if (bitmap.empty()) {
		return;
	}

	SDL_Surface* const surface{SDL_ConvertSurface(bitmap.m_surface.get(), static_cast<SDL_PixelFormat>(format))};
	if (!surface) {
		throw out_of_memory{"bitmap allocation"};
	}
	m_surface.reset(surface);
}

tr::bitmap::bitmap(sub_bitmap source, pixel_format format)
	: bitmap{source.size(), format}
{
	blit(glm::ivec2{0, 0}, source);
}

void tr::bitmap::sdl_surface_deleter::operator()(SDL_Surface* surface) noexcept
{
	SDL_DestroySurface(surface);
}

//

tr::bitmap::reference tr::bitmap::operator[](int x, int y) noexcept
{
	TR_ASSERT(rectangle{size()}.contains(glm::ivec2{x, y}), "Tried to access pixel at ({}, {}) in a bitmap of size {}x{}.", x, y, size().x,
			  size().y);

	const int offset{y * m_surface->pitch + x * SDL_BYTESPERPIXEL(m_surface->format)};
	return reference{static_cast<std::byte*>(m_surface->pixels) + offset, static_cast<pixel_format>(m_surface->format)};
}

tr::bitmap::reference tr::bitmap::operator[](glm::ivec2 pos) noexcept
{
	return (*this)[pos.x, pos.y];
}

tr::bitmap::const_reference tr::bitmap::operator[](int x, int y) const noexcept
{
	TR_ASSERT(rectangle{size()}.contains(glm::ivec2{x, y}), "Tried to access pixel at ({}, {}) in a bitmap of size {}x{}.", x, y, size().x,
			  size().y);

	const int offset{y * m_surface->pitch + x * SDL_BYTESPERPIXEL(m_surface->format)};
	return const_reference{static_cast<const std::byte*>(m_surface->pixels) + offset, static_cast<pixel_format>(m_surface->format)};
}

tr::bitmap::const_reference tr::bitmap::operator[](glm::ivec2 pos) const noexcept
{
	return (*this)[pos.x, pos.y];
}

std::byte* tr::bitmap::data() noexcept
{
	return m_surface ? static_cast<std::byte*>(m_surface->pixels) : nullptr;
}

const std::byte* tr::bitmap::data() const noexcept
{
	return m_surface ? static_cast<const std::byte*>(m_surface->pixels) : nullptr;
}

tr::bitmap::operator tr::sub_bitmap() const noexcept
{
	return sub_bitmap{m_surface.get(), rectangle{size()}};
}

//

tr::bitmap::iterator tr::bitmap::begin() noexcept
{
	return iterator{data(), pitch(), size().x, format(), 0};
}

tr::bitmap::const_iterator tr::bitmap::begin() const noexcept
{
	return cbegin();
}

tr::bitmap::const_iterator tr::bitmap::cbegin() const noexcept
{
	return const_iterator{data(), pitch(), size().x, format(), 0};
}

tr::bitmap::iterator tr::bitmap::end() noexcept
{
	const glm::ivec2 size{this->size()};
	const int pitch{this->pitch()};
	return iterator{data(), pitch, size.x, format(), size.y * pitch * (size.x > 0)};
}

tr::bitmap::const_iterator tr::bitmap::end() const noexcept
{
	return cend();
}

tr::bitmap::const_iterator tr::bitmap::cend() const noexcept
{
	const glm::ivec2 size{this->size()};
	const int pitch{this->pitch()};
	return const_iterator{data(), pitch, size.x, format(), size.y * pitch * (size.x > 0)};
}

//

void tr::bitmap::blit(glm::ivec2 tl, sub_bitmap source) noexcept
{
	if (source.empty()) {
		return;
	}

	const rectangle<int> source_region{source.region()};

	TR_ASSERT(rectangle{size()}.contains(rectangle{tl, source.size()}),
			  "Tried to blit to out-of-bounds region from ({}, {}) to ({}, {}) in a bitmap of size {}x{}.", tl.x, tl.y,
			  tl.x + source_region.size.x, tl.y + source_region.size.y, size().x, size().y);

	const SDL_Rect sdl_source{source_region.tl.x, source_region.tl.y, source_region.size.x, source_region.size.y};
	const SDL_Rect sdl_destination{tl.x, tl.y, source_region.size.x, source_region.size.y};
	SDL_BlitSurface(source.sdl_surface(), &sdl_source, m_surface.get(), &sdl_destination);
}

void tr::bitmap::fill(rectangle<int> region, rgba<u8> color) noexcept
{
	TR_ASSERT(rectangle{size()}.contains(region), "Tried to fill out-of-bounds region from ({}, {}) to ({}, {}) in a bitmap of size {}x{}.",
			  region.tl.x, region.tl.y, region.tl.x + region.size.x, region.tl.y + region.size.y, size().x, size().y);

	if (region.size.x <= 0 || region.size.y <= 0) {
		return;
	}

	const SDL_Rect sdl_rect{region.tl.x, region.tl.y, region.size.x, region.size.y};
	const SDL_PixelFormatDetails* const sdl_details{SDL_GetPixelFormatDetails(m_surface->format)};
	const SDL_Palette* const sdl_palette{SDL_GetSurfacePalette(m_surface.get())};
	const u32 sdl_color{SDL_MapRGBA(sdl_details, sdl_palette, color.r, color.g, color.b, color.a)};
	SDL_FillSurfaceRect(m_surface.get(), &sdl_rect, sdl_color);
}

//

bool tr::bitmap::empty() const noexcept
{
	return !m_surface;
}

glm::ivec2 tr::bitmap::size() const noexcept
{
	return m_surface ? glm::ivec2{m_surface->w, m_surface->h} : glm::ivec2{0, 0};
}

tr::pixel_format tr::bitmap::format() const noexcept
{
	return m_surface ? static_cast<pixel_format>(m_surface->format) : pixel_format::r8;
}

int tr::bitmap::pitch() const noexcept
{
	return m_surface ? m_surface->pitch : 0;
}

SDL_Surface* tr::bitmap::sdl_surface() const noexcept
{
	return m_surface.get();
}

//

tr::sub_bitmap tr::bitmap::sub(rectangle<int> region) const noexcept
{
	region = region.canonical();

	TR_ASSERT(rectangle{size()}.contains(region),
			  "Tried to create out-of-bounds sub-bitmap from ({}, {}) to ({}, {}) in a sub-bitmap of size {}x{}.", region.tl.x, region.tl.y,
			  region.tl.x + region.size.x, region.tl.y + region.size.y, size().x, size().y);

	return sub_bitmap{m_surface.get(), region};
}

void tr::bitmap::save(const std::filesystem::path& path) const
{
	if (empty()) {
		throw bitmap_save_error{path.string(), "Cannot save empty bitmap"};
	}
	else if (!IMG_SavePNG(m_surface.get(), TR_PATH_CSTR(path))) {
		throw bitmap_save_error{path.string(), SDL_GetError()};
	}
}

//

tr::bitmap tr::create_checkerboard(glm::ivec2 size)
{
	if (size.x <= 0 || size.y <= 0) {
		return bitmap{};
	}

	constexpr rgba<u8> black{0, 0, 0, 255};
	constexpr rgba<u8> magenta{255, 0, 255, 255};
	const int left_width{size.x / 2};
	const int right_width{size.x - left_width};
	const int top_height{size.y / 2};
	const int bottom_height{size.y - top_height};
	const rectangle<int> top_left{glm::ivec2{0, 0}, glm::ivec2{left_width, top_height}};
	const rectangle<int> top_right{glm::ivec2{left_width, 0}, glm::ivec2{right_width, top_height}};
	const rectangle<int> bottom_left{glm::ivec2{0, top_height}, glm::ivec2{left_width, bottom_height}};
	const rectangle<int> bottom_right{glm::ivec2{left_width, top_height}, glm::ivec2{right_width, bottom_height}};

	bitmap bitmap{size, pixel_format::rgb24};
	bitmap.fill(top_left, black);
	bitmap.fill(top_right, magenta);
	bitmap.fill(bottom_left, magenta);
	bitmap.fill(bottom_right, black);
	return bitmap;
}

tr::bitmap tr::load_embedded_bitmap(std::span<const std::byte> data)
{
	SDL_Surface* const loaded_surface{IMG_Load_IO(SDL_IOFromConstMem(data.data(), data.size()), true)};
	if (!loaded_surface) {
		throw bitmap_load_error{"<embedded>", SDL_GetError()};
	}

	const SDL_PixelFormat format{loaded_surface->format};
	if (SDL_ISPIXELFORMAT_INDEXED(format) && SDL_PIXELTYPE(format) != SDL_PIXELTYPE_INDEX8) {
		SDL_Surface* const converted_surface{SDL_ConvertSurface(loaded_surface, SDL_PIXELFORMAT_INDEX8)};
		SDL_DestroySurface(loaded_surface);
		if (!converted_surface) {
			throw out_of_memory{"bitmap allocation"};
		}
		return bitmap{converted_surface};
	}
	else if (SDL_ISPIXELFORMAT_FOURCC(format) || SDL_ISPIXELFORMAT_FLOAT(format) ||
			 (SDL_ISPIXELFORMAT_ARRAY(format) && SDL_PIXELTYPE(format) >= SDL_PIXELTYPE_ARRAYU16) || SDL_ISPIXELFORMAT_10BIT(format)) {
		SDL_Surface* const converted_surface{SDL_ConvertSurface(loaded_surface, SDL_PIXELFORMAT_RGBA32)};
		SDL_DestroySurface(loaded_surface);
		if (!converted_surface) {
			throw out_of_memory{"bitmap allocation"};
		}
		return bitmap{converted_surface};
	}
	else {
		return bitmap{loaded_surface};
	}
}

tr::bitmap tr::load_bitmap_file(const std::filesystem::path& path)
{
#ifdef _WIN32
	const std::string path_string{path.string()};
#else
	const zstring_view path_string{path.c_str()};
#endif

	if (!is_regular_file(path)) {
		throw bitmap_load_error{path_string, "File not found."};
	}

	SDL_Surface* const loaded_surface{IMG_Load(path_string.c_str())};
	if (!loaded_surface) {
		throw bitmap_load_error{path_string, SDL_GetError()};
	}

	const SDL_PixelFormat format{loaded_surface->format};
	if (SDL_ISPIXELFORMAT_INDEXED(format) && SDL_PIXELTYPE(format) != SDL_PIXELTYPE_INDEX8) {
		SDL_Surface* const converted_surface{SDL_ConvertSurface(loaded_surface, SDL_PIXELFORMAT_INDEX8)};
		SDL_DestroySurface(loaded_surface);
		if (!converted_surface) {
			throw out_of_memory{"bitmap allocation"};
		}
		return bitmap{converted_surface};
	}
	else if (SDL_ISPIXELFORMAT_FOURCC(format) || SDL_ISPIXELFORMAT_FLOAT(format) ||
			 (SDL_ISPIXELFORMAT_ARRAY(format) && SDL_PIXELTYPE(format) >= SDL_PIXELTYPE_ARRAYU16) || SDL_ISPIXELFORMAT_10BIT(format)) {
		SDL_Surface* const converted_surface{SDL_ConvertSurface(loaded_surface, SDL_PIXELFORMAT_RGBA32)};
		SDL_DestroySurface(loaded_surface);
		if (!converted_surface) {
			throw out_of_memory{"bitmap allocation"};
		}
		return bitmap{converted_surface};
	}
	else {
		return bitmap{loaded_surface};
	}
}