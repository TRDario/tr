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

tr::bitmap::bitmap(SDL_Surface* ptr)
	: m_ptr{ptr}
{
	if (!ptr) {
		throw out_of_memory{"bitmap allocation"};
	}

	const SDL_PixelFormat format{ptr->format};
	if (SDL_ISPIXELFORMAT_INDEXED(format) && SDL_PIXELTYPE(format) != SDL_PIXELTYPE_INDEX8) {
		*this = bitmap{*this, pixel_format::r8};
	}
	else if (SDL_ISPIXELFORMAT_FOURCC(format) || SDL_ISPIXELFORMAT_FLOAT(format) ||
			 (SDL_ISPIXELFORMAT_ARRAY(format) && SDL_PIXELTYPE(format) >= SDL_PIXELTYPE_ARRAYU16) || SDL_ISPIXELFORMAT_10BIT(format)) {
		*this = bitmap{*this, pixel_format::rgba32};
	}
}

tr::bitmap::bitmap(glm::ivec2 size, pixel_format format)
	: bitmap{SDL_CreateSurface(size.x, size.y, static_cast<SDL_PixelFormat>(format))}
{
}

tr::bitmap::bitmap(const bitmap& bitmap, pixel_format format)
	: tr::bitmap{SDL_ConvertSurface(bitmap.unwrap(), static_cast<SDL_PixelFormat>(format))}
{
}

tr::bitmap::bitmap(sub_bitmap source, pixel_format format)
	: bitmap{source.size(), format}
{
	blit({}, source);
}

void tr::bitmap::deleter::operator()(SDL_Surface* ptr) noexcept
{
	SDL_DestroySurface(ptr);
}

//

tr::bitmap::operator tr::sub_bitmap() const noexcept
{
	return sub(rectangle<int>{size()});
}

tr::sub_bitmap tr::bitmap::sub(rectangle<int> region) const noexcept
{
	return sub_bitmap{*this, region};
}

//

bool tr::bitmap::valid() const noexcept
{
	return static_cast<bool>(m_ptr);
}

glm::ivec2 tr::bitmap::size() const noexcept
{
	TR_ASSERT(valid(), "Tried to get the size of a bitmap in an invalid state.");

	return glm::ivec2{m_ptr->w, m_ptr->h};
}

tr::pixel_format tr::bitmap::format() const noexcept
{
	TR_ASSERT(valid(), "Tried to get the format of a bitmap in an invalid state.");

	return static_cast<pixel_format>(m_ptr->format);
}

int tr::bitmap::pitch() const noexcept
{
	TR_ASSERT(valid(), "Tried to get the pitch of a bitmap in an invalid state.");

	return m_ptr->pitch;
}

//

tr::bitmap::reference tr::bitmap::operator[](int x, int y) noexcept
{
	return *(begin() + glm::ivec2{x, y});
}

tr::bitmap::reference tr::bitmap::operator[](glm::ivec2 pos) noexcept
{
	return *(begin() + pos);
}

tr::bitmap::const_reference tr::bitmap::operator[](int x, int y) const noexcept
{
	return *(begin() + glm::ivec2{x, y});
}

tr::bitmap::const_reference tr::bitmap::operator[](glm::ivec2 pos) const noexcept
{
	return *(begin() + pos);
}

std::byte* tr::bitmap::data() noexcept
{
	TR_ASSERT(valid(), "Tried to get the data of a bitmap in an invalid state.");

	return static_cast<std::byte*>(m_ptr->pixels);
}

const std::byte* tr::bitmap::data() const noexcept
{
	TR_ASSERT(valid(), "Tried to get the data of a bitmap in an invalid state.");

	return static_cast<const std::byte*>(m_ptr->pixels);
}

//

tr::bitmap::iterator tr::bitmap::begin() noexcept
{
	TR_ASSERT(valid(), "Tried to get an iterator to the beginning of a bitmap in an invalid state.");

	return iterator{data(), m_ptr->pitch, m_ptr->w, format(), 0};
}

tr::bitmap::const_iterator tr::bitmap::begin() const noexcept
{
	return cbegin();
}

tr::bitmap::const_iterator tr::bitmap::cbegin() const noexcept
{
	TR_ASSERT(valid(), "Tried to get an iterator to the beginning of a bitmap in an invalid state.");

	return sub_bitmap{*this}.begin();
}

tr::bitmap::iterator tr::bitmap::end() noexcept
{
	TR_ASSERT(valid(), "Tried to get an iterator to the end of a bitmap in an invalid state.");

	return iterator{data(), m_ptr->pitch, m_ptr->w, format(), m_ptr->h * m_ptr->pitch};
}

tr::bitmap::const_iterator tr::bitmap::end() const noexcept
{
	TR_ASSERT(valid(), "Tried to get an iterator to the end of a bitmap in an invalid state.");

	return cend();
}

tr::bitmap::const_iterator tr::bitmap::cend() const noexcept
{
	TR_ASSERT(valid(), "Tried to get an iterator to the end of a bitmap in an invalid state.");

	return sub_bitmap{*this}.end();
}

//

void tr::bitmap::blit(glm::ivec2 tl, sub_bitmap source) noexcept
{
	TR_ASSERT(valid(), "Tried to blit to a bitmap in an invalid state.");
	TR_ASSERT(rectangle<int>{size()}.contains(tl + source.size()),
			  "Tried to blit to out-of-bounds region from ({}, {}) to ({}, {}) in a bitmap of size {}x{}.", tl.x, tl.y,
			  tl.x + source.size().x, tl.y + source.size().y, size().x, size().y);

	const rectangle<int> source_region{source.region()};
	const SDL_Rect sdl_source{source_region.tl.x, source_region.tl.y, source.size().x, source.size().y};
	const SDL_Rect sdl_destination{tl.x, tl.y, source.size().x, source.size().y};
	SDL_BlitSurface(source.unwrap(), &sdl_source, m_ptr.get(), &sdl_destination);
}

void tr::bitmap::fill(rectangle<int> region, rgba<u8> color) noexcept
{
	TR_ASSERT(rectangle<int>{size()}.contains(region.tl + region.size),
			  "Tried to fill out-of-bounds region from ({}, {}) to ({}, {}) in a bitmap of size {}x{}.", region.tl.x, region.tl.y,
			  region.tl.x + region.size.x, region.tl.y + region.size.y, size().x, size().y);

	const SDL_Rect sdl_rect{region.tl.x, region.tl.y, region.size.x, region.size.y};
	const SDL_PixelFormatDetails* sdl_details{SDL_GetPixelFormatDetails(m_ptr->format)};
	const SDL_Palette* sdl_palette{SDL_GetSurfacePalette(m_ptr.get())};
	const u32 sdl_color{SDL_MapRGBA(sdl_details, sdl_palette, color.r, color.g, color.b, color.a)};
	SDL_FillSurfaceRect(m_ptr.get(), &sdl_rect, sdl_color);
}

//

void tr::bitmap::save(const std::filesystem::path& path) const
{
	TR_ASSERT(valid(), "Tried to save a bitmap in an invalid state.");

	if (!IMG_SavePNG(m_ptr.get(), TR_PATH_CSTR(path))) {
		throw bitmap_save_error{path.string(), SDL_GetError()};
	}
}

//

SDL_Surface* tr::bitmap::unwrap() const noexcept
{
	return m_ptr.get();
}

//

tr::bitmap tr::create_checkerboard(glm::ivec2 size)
{
	constexpr rgba<u8> black{0, 0, 0, 255};
	constexpr rgba<u8> magenta{255, 0, 255, 255};
	const glm::ivec2 first_half_size{size / 2};
	const glm::ivec2 second_half_size{size - first_half_size};

	bitmap bitmap{size, pixel_format::rgb24};
	bitmap.fill(rectangle<int>{{0, 0}, {first_half_size}}, black);
	bitmap.fill(rectangle<int>{{first_half_size.x, 0}, {second_half_size.x, first_half_size.y}}, magenta);
	bitmap.fill(rectangle<int>{{0, first_half_size.y}, {first_half_size.x, second_half_size.y}}, magenta);
	bitmap.fill(rectangle<int>{{first_half_size}, {second_half_size}}, black);
	return bitmap;
}

tr::bitmap tr::load_embedded_bitmap(std::span<const std::byte> data)
{
	return bitmap{IMG_Load_IO(SDL_IOFromConstMem(data.data(), data.size()), true)};
}

tr::bitmap tr::load_bitmap_file(const std::filesystem::path& path)
{
	if (!is_regular_file(path)) {
		throw bitmap_load_error{path.string(), "File not found."};
	}

	SDL_Surface* const ptr{IMG_Load(TR_PATH_CSTR(path))};
	if (!ptr) {
		throw bitmap_load_error{path.string(), SDL_GetError()};
	}
	return bitmap{ptr};
}