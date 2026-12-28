/// @file
/// @brief Provides `tr::sub_bitmap`.

#pragma once
#include <tr/utility/rectangle.hpp>

namespace tr
{
	class const_pixel_iterator;
	class const_pixel_proxy;
	enum class pixel_format;
} // namespace tr

struct SDL_Surface;

//

namespace tr
{
	/// @ingroup bitmap
	/// @brief Object that can refer to a rectangular region of a constant two-dimensional bitmap image in CPU memory.
	/// @details
	/// `tr::sub_bitmap` objects act as lightweight references to regions of bitmaps managed by `tr::bitmap` objects, and are intended to be
	/// passed around by value.
	///
	/// `tr::sub_bitmap` objects may be 'empty', i.e. in a state where they either do not refer to any bitmap, or refer to a bitmap region
	/// consisting of no pixels. They remain fully usable in this state, though some operations are meaningless for such objects.
	///
	/// The pixels of a sub-bitmap can be iterated through. When iterated with one-dimensional offsets, the pixels are iterated
	/// left-to-right, top-to-bottom. Sub-bitmaps model a random access range.
	/// @invalidation A sub-bitmap is invalidated when an operation invalidates its parent bitmap.
	class sub_bitmap
	{
	  public:
		/// @name Container traits
		/// @{

		/// @brief Immutable pixel reference used by the sub-bitmap.
		using reference = const_pixel_proxy;

		/// @brief Immutable iterator used by the sub-bitmap.
		using iterator = const_pixel_iterator;

		/// @}
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty sub-bitmap.
		[[nodiscard]] sub_bitmap() noexcept = default;

		/// @cond sdl_interop
		/// @brief Constructs a sub-bitmap over a raw SDL surface.
		/// @param surface Pointer to an SDL surface.
		/// @param region Region of the sub-bitmap in the coordinate system of `surface`.
		/// @pre
		/// `surface` must be in a pixel format mappable to `tr::pixel_format`.
		///
		/// `region` must be expressed with a canonical representation.
		[[nodiscard]] sub_bitmap(SDL_Surface* surface, rectangle<int> region) noexcept;
		/// @endcond

		/// @brief Constructs a sub-bitmap by copying from another sub-bitmap.
		/// @details Sub-bitmaps are trivially copyable.
		/// @param rhs Sub-bitmap to copy.
		[[nodiscard]] sub_bitmap(const sub_bitmap& rhs) noexcept = default;

		/// @brief Replaces the sub-bitmap with a copy of another sub-bitmap.
		/// @details Sub-bitmaps are trivially copyable.
		/// @param rhs Sub-bitmap to copy.
		/// @return Reference to `*this`.
		[[nodiscard]] sub_bitmap& operator=(const sub_bitmap& rhs) noexcept = default;

		/// @}
		/// @name Element access
		/// @{

		/// @brief Returns an immutable proxy to a pixel of the bitmap.
		/// @param x, y Position of the pixel within the bitmap.
		/// @pre The pixel must be within the bounds of the bitmap.
		/// @return Reference to a pixel of the bitmap.
		[[nodiscard]] reference operator[](int x, int y) const noexcept;

		/// @brief Returns an immutable proxy to a pixel of the bitmap.
		/// @param pos Position of the pixel within the bitmap.
		/// @pre The pixel must be within the bounds of the bitmap.
		/// @return Reference to a pixel of the bitmap.
		[[nodiscard]] reference operator[](glm::ivec2 pos) const noexcept;

		/// @brief Returns a pointer to the raw data of the bitmap.
		/// @return Pointer to the raw data of the bitmap.
		[[nodiscard]] const std::byte* data() const noexcept;

		/// @}
		/// @name Iterators
		/// @{

		/// @brief Returns an immutable iterator to the beginning of the sub-bitmap.
		/// @return Iterator to the beginning of the sub-bitmap.
		[[nodiscard]] iterator begin() const noexcept;

		/// @brief Returns an immutable iterator to one past the end of the sub-bitmap.
		/// @return Iterator to the end of the sub-bitmap.
		[[nodiscard]] iterator end() const noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Checks whether the sub-bitmap has no pixels.
		/// @return `true` if the sub-bitmap has no pixels, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept;

		/// @brief Returns the region the sub-bitmap occupies within the parent bitmap.
		/// @return Region the sub-bitmap occupies within the parent bitmap.
		[[nodiscard]] rectangle<int> region() const noexcept;

		/// @brief Returns the size of the sub-bitmap.
		/// @return Size of the sub-bitmap.
		[[nodiscard]] glm::ivec2 size() const noexcept;

		/// @brief Returns the format of the bitmap.
		/// @return Format of the bitmap.
		[[nodiscard]] pixel_format format() const noexcept;

		/// @brief Returns the pitch of the bitmap.
		/// @return Pitch of the bitmap.
		[[nodiscard]] int pitch() const noexcept;

		/// @cond sdl_interop
		/// @brief Returns the underlying SDL surface pointer.
		/// @return Underlying SDL surface pointer.
		[[nodiscard]] SDL_Surface* sdl_surface() const noexcept;
		/// @endcond

		/// @}
		/// @name Operations
		/// @{

		/// @brief Returns a sub-bitmap of the sub-bitmap.
		/// @param region Region of the sub-bitmap to create a sub-bitmap of.
		/// @pre `region` must be entirely within the bounds of the sub-bitmap.
		/// @return Sub-bitmap of the sub-bitmap.
		[[nodiscard]] sub_bitmap sub(rectangle<int> region) const noexcept;

		/// @}

	  private:
		/// @brief Underlying SDL surface pointer.
		SDL_Surface* m_surface{nullptr};

		/// @brief Region of the sub-bitmap within the bitmap.
		rectangle<int> m_region{0, 0};
	};
} // namespace tr