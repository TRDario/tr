/// @file
/// @brief Implements sub_bitmap.hpp.

#include <SDL3/SDL.h>
#include <tr/sysgfx/bitmap.hpp>
#include <tr/sysgfx/pixel_iterator.hpp>
#include <tr/sysgfx/pixel_proxy.hpp>
#include <tr/sysgfx/sub_bitmap.hpp>

//

tr::sub_bitmap::sub_bitmap(SDL_Surface* surface, rectangle<int> region) noexcept
	: m_surface{surface}
	, m_region{region}
{
	TR_ASSERT(!surface || (!SDL_ISPIXELFORMAT_FOURCC(surface->format) && !SDL_ISPIXELFORMAT_FLOAT(surface->format) &&
						   !SDL_ISPIXELFORMAT_10BIT(surface->format) &&
						   (!SDL_ISPIXELFORMAT_INDEXED(surface->format) || SDL_PIXELTYPE(surface->format) == SDL_PIXELTYPE_INDEX8) &&
						   !(SDL_ISPIXELFORMAT_ARRAY(surface->format) && SDL_PIXELTYPE(surface->format) >= SDL_PIXELTYPE_ARRAYU16)),
			  "Tried to construct a sub-bitmap with an unsupported pixel format.");
	TR_ASSERT(region == region.canonical(), "Tried to construct a sub-bitmap with a non-canonical region.");
	TR_ASSERT_VARIABLE(const rectangle<int> surface_rectangle{surface ? glm::ivec2{surface->w, surface->h} : glm::ivec2{0, 0}});
	TR_ASSERT(surface_rectangle.contains(region), "Tried to construct a sub-bitmap from ({}, {}) to ({}, {}) in a surface of size {}x{}.",
			  region.tl.x, region.tl.y, region.tl.x + region.size.x, region.tl.y + region.size.y, surface_rectangle.size.x,
			  surface_rectangle.size.y);
}

//

tr::sub_bitmap::reference tr::sub_bitmap::operator[](int x, int y) const noexcept
{
	TR_ASSERT(rectangle{m_region.size}.contains(glm::ivec2{x, y}), "Tried to access pixel at ({}, {}) in a sub-bitmap of size {}x{}.", x, y,
			  m_region.size.x, m_region.size.y);
	[[assume(m_surface)]];

	const int offset{(m_region.tl.y + y) * m_surface->pitch + (m_region.tl.x + x) * SDL_BYTESPERPIXEL(m_surface->format)};
	return reference{static_cast<const std::byte*>(m_surface->pixels) + offset, static_cast<pixel_format>(m_surface->format)};
}

tr::sub_bitmap::reference tr::sub_bitmap::operator[](glm::ivec2 pos) const noexcept
{
	return (*this)[pos.x, pos.y];
}

const std::byte* tr::sub_bitmap::data() const noexcept
{
	return m_surface ? static_cast<const std::byte*>(m_surface->pixels) + m_surface->pitch * m_region.tl.y +
						   SDL_BYTESPERPIXEL(m_surface->format) * m_region.tl.x
					 : nullptr;
}

//

tr::sub_bitmap::iterator tr::sub_bitmap::begin() const noexcept
{
	return iterator{data(), pitch(), m_region.size.x, format(), 0};
}

tr::sub_bitmap::iterator tr::sub_bitmap::end() const noexcept
{
	const int pitch{this->pitch()};
	return iterator{data(), pitch, m_region.size.x, format(), m_region.size.y * pitch * (m_region.size.x > 0)};
}

//

bool tr::sub_bitmap::empty() const noexcept
{
	return !m_surface || m_region.size.x == 0 || m_region.size.y == 0;
}

tr::rectangle<int> tr::sub_bitmap::region() const noexcept
{
	return m_region;
}

glm::ivec2 tr::sub_bitmap::size() const noexcept
{
	return m_region.size;
}

tr::pixel_format tr::sub_bitmap::format() const noexcept
{
	return m_surface ? static_cast<pixel_format>(m_surface->format) : pixel_format::r8;
}

int tr::sub_bitmap::pitch() const noexcept
{
	return m_surface ? m_surface->pitch : 0;
}

SDL_Surface* tr::sub_bitmap::sdl_surface() const noexcept
{
	return m_surface;
}

//

tr::sub_bitmap tr::sub_bitmap::sub(rectangle<int> region) const noexcept
{
	region = region.canonical();

	TR_ASSERT(rectangle{m_region.size}.contains(region),
			  "Tried to create out-of-bounds sub-bitmap from ({}, {}) to ({}, {}) in a sub-bitmap of size {}x{}.", region.tl.x, region.tl.y,
			  region.tl.x + region.size.x, region.tl.y + region.size.y, m_region.size.x, m_region.size.y);

	return sub_bitmap{m_surface, rectangle<int>{region.tl + m_region.tl, region.size}};
}