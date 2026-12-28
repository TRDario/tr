/// @file
/// @brief Provides `tr::const_pixel_iterator` and `tr::pixel_iterator`.

#pragma once
#include <tr/sysgfx/pixel_format.hpp>
#include <tr/utility/integer.hpp>
#include <tr/utility/iterator_interface.hpp>
#include <tr/utility/opt_ref.hpp>

namespace tr
{
	class const_pixel_proxy;
	class pixel_proxy;
} // namespace tr

//

namespace tr
{
	/// @ingroup bitmap
	/// @brief Iterator to an immutable bitmap pixel.
	/// @details When iterated with one-dimensional offsets, pixels are iterated left-to-right, top-to-bottom. Pixel iterators may also be
	/// advanced directly in 2D. Pixel iterators model a random access iterator.
	class const_pixel_iterator : public iterator_interface<const_pixel_iterator, glm::ivec2>
	{
	  public:
		/// @name Iterator traits
		/// @{

		/// @brief Value type used by the iterator.
		using value_type = const_pixel_proxy;

		/// @brief Pointer type used by the iterator.
		using pointer = const value_type*;

		/// @brief Difference type used by the iterator.
		using difference_type = int;

		/// @brief Iterator category of the iterator.
		using iterator_category = std::random_access_iterator_tag;

		/// @brief Iterator concept of the iterator.
		using iterator_concept = std::random_access_iterator_tag;

		/// @}
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @cond implementation_details
		/// @brief Constructs a singular iterator.
		[[nodiscard]] const_pixel_iterator() noexcept = default;

		/// @brief Constructs an iterator to a bitmap pixel.
		/// @param bitmap_begin Pointer to the beginning of the bitmap pixel data.
		/// @param bitmap_pitch Pitch of the bitmap in bytes.
		/// @param bitmap_width Width of the bitmap in pixels.
		/// @param bitmap_format Pixel format of the bitmap.
		/// @param byte_offset Byte offset within the bitmap pixel data.
		[[nodiscard]] const_pixel_iterator(const std::byte* bitmap_begin, int bitmap_pitch, int bitmap_width, pixel_format bitmap_format,
										   int byte_offset) noexcept;
		/// @endcond

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Increments the iterator.
		/// @pre The iterator must not be singular.
		/// @return Reference to `*this`.
		const_pixel_iterator& operator++() noexcept;

		/// @brief Advances the iterator.
		/// @param diff Amount to advance the iterator by.
		/// @pre The iterator must not be singular.
		/// @return Reference to `*this`.
		const_pixel_iterator& operator+=(difference_type diff) noexcept;

		/// @brief Advances an iterator.
		/// @param diff Amount to advance the iterator by.
		/// @pre The iterator must not be singular.
		/// @return Reference to `*this`.
		const_pixel_iterator& operator+=(glm::ivec2 diff) noexcept;

		/// @brief Decrements the iterator.
		/// @pre The iterator must not be singular.
		/// @return Reference to `*this`.
		const_pixel_iterator& operator--() noexcept;

		/// @brief Advances the iterator backwards.
		/// @param diff Amount to advance the iterator backwards by.
		/// @pre The iterator must not be singular.
		/// @return Reference to `*this`.
		const_pixel_iterator& operator-=(difference_type diff) noexcept;

		/// @brief Advances an iterator backwards.
		/// @param diff Amount to advance the iterator backwards by.
		/// @pre The iterator must not be singular.
		/// @return Reference to `*this`.
		const_pixel_iterator& operator-=(glm::ivec2 diff) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Dereferences the iterator.
		/// @pre The iterator must not be singular.
		/// @return Reference to the pixel the iterator points to.
		[[nodiscard]] value_type operator*() const noexcept;

		/// @brief Returns the 2D position of the iterator within the bitmap.
		/// @pre The iterator must not be singular.
		/// @return Position of the iterator within the bitmap.
		[[nodiscard]] glm::ivec2 position() const noexcept;

		/// @}
		/// @name Comparison
		/// @{

		/// @brief Compares pixel iterators.
		/// @param lhs, rhs Iterators to compare.
		/// @pre The iterators must refer to the same top-level bitmap.
		/// @return Ordering of the iterators.
		friend std::strong_ordering operator<=>(const const_pixel_iterator& lhs, const const_pixel_iterator& rhs) noexcept;

		/// @brief Compares pixel iterators for equality.
		/// @param lhs, rhs Iterators to compare.
		/// @pre The iterators must refer to the same top-level bitmap.
		/// @return `true` if the iterators point to the same pixel, `false` otherwise.
		friend bool operator==(const const_pixel_iterator& lhs, const const_pixel_iterator& rhs) noexcept;

		/// @brief Returns the distance between two iterators.
		/// @param lhs, rhs Iterators to get the distance between.
		/// @pre The iterators must refer to the same top-level bitmap.
		/// @return Distance between `lhs` and `rhs`.
		friend difference_type operator-(const const_pixel_iterator& lhs, const const_pixel_iterator& rhs) noexcept;

		/// @}

	  private:
		/// @brief Pointer to the beginning of the top-level bitmap's pixel data.
		const std::byte* m_bitmap_begin;

		/// @brief Pitch of the bitmap in bytes.
		int m_bitmap_pitch;

		/// @brief Width of the bitmap in pixels.
		int m_bitmap_width;

		/// @brief Pixel format of the bitmap.
		pixel_format m_bitmap_format;

		/// @brief Byte offset within the bitmap.
		int m_byte_offset;

		/// @name Observers
		/// @{

		/// @brief Returns the pixel offset from the beginning of the bitmap.
		/// @pre The iterator must not be singular.
		/// @return Pixel offset of the iterator from the beginning of the bitmap.
		[[nodiscard]] difference_type pixel_offset() const noexcept;

		/// @}
	};

	/// @ingroup bitmap
	/// @brief Iterator to a mutable bitmap pixel.
	/// @details When iterated with one-dimensional offsets, pixels are iterated left-to-right, top-to-bottom. Pixel iterators may also be
	/// advanced directly in 2D. Pixel iterators model a random access iterator.
	class pixel_iterator : public iterator_interface<pixel_iterator, glm::ivec2>
	{
	  public:
		/// @name Iterator traits
		/// @{

		/// @brief Value type used by the iterator.
		using value_type = pixel_proxy;

		/// @brief Reference type used by the iterator.
		using reference = pixel_proxy;

		/// @brief Constant reference type used by the iterator.
		using const_reference = const pixel_proxy;

		/// @brief Pointer type used by the iterator.
		using pointer = const value_type*;

		/// @brief Difference type used by the iterator.
		using difference_type = int;

		/// @brief Iterator category of the iterator.
		using iterator_category = std::random_access_iterator_tag;

		/// @brief Iterator concept of the iterator.
		using iterator_concept = std::random_access_iterator_tag;

		/// @}
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @cond implementation_details
		/// @brief Constructs a singular iterator.
		[[nodiscard]] pixel_iterator() noexcept = default;

		/// @brief Constructs an iterator to a bitmap pixel.
		/// @param bitmap_begin Pointer to the beginning of the bitmap pixel data.
		/// @param bitmap_pitch Pitch of the bitmap in bytes.
		/// @param bitmap_width Width of the bitmap in pixels.
		/// @param bitmap_format Pixel format of the bitmap.
		/// @param byte_offset Byte offset within the bitmap pixel data.
		[[nodiscard]] pixel_iterator(std::byte* bitmap_begin, int bitmap_pitch, int bitmap_width, pixel_format bitmap_format,
									 int byte_offset) noexcept;
		/// @endcond

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Increments the iterator.
		/// @pre The iterator must not be singular.
		/// @return Reference to `*this`.
		pixel_iterator& operator++() noexcept;

		/// @brief Advances the iterator.
		/// @param diff Amount to advance the iterator by.
		/// @pre The iterator must not be singular.
		/// @return Reference to `*this`.
		pixel_iterator& operator+=(difference_type diff) noexcept;

		/// @brief Advances an iterator.
		/// @param diff Amount to advance the iterator by.
		/// @pre The iterator must not be singular.
		/// @return Reference to `*this`.
		pixel_iterator& operator+=(glm::ivec2 diff) noexcept;

		/// @brief Decrements the iterator.
		/// @pre The iterator must not be singular.
		/// @return Reference to `*this`.
		pixel_iterator& operator--() noexcept;

		/// @brief Advances the iterator backwards.
		/// @param diff Amount to advance the iterator backwards by.
		/// @pre The iterator must not be singular.
		/// @return Reference to `*this`.
		pixel_iterator& operator-=(difference_type diff) noexcept;

		/// @brief Advances an iterator backwards.
		/// @param diff Amount to advance the iterator backwards by.
		/// @pre The iterator must not be singular.
		/// @return Reference to `*this`.
		pixel_iterator& operator-=(glm::ivec2 diff) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Dereferences the iterator.
		/// @pre The iterator must not be singular.
		/// @return Reference to the pixel the iterator points to.
		[[nodiscard]] value_type operator*() const noexcept;

		/// @brief Returns the 2D position of the iterator within the bitmap.
		/// @pre The iterator must not be singular.
		/// @return Position of the iterator within the bitmap.
		[[nodiscard]] glm::ivec2 position() const noexcept;

		/// @brief Converts the pixel iterator into a constant pixel iterator.
		/// @return Equivalent constant pixel iterator.
		[[nodiscard]] operator const_pixel_iterator() const noexcept;

		/// @}
		/// @name Comparison
		/// @{

		/// @brief Compares pixel iterators.
		/// @param lhs, rhs Iterators to compare.
		/// @pre The iterators must refer to the same top-level bitmap.
		/// @return Ordering of the iterators.
		friend std::strong_ordering operator<=>(const pixel_iterator& lhs, const pixel_iterator& rhs) noexcept;

		/// @brief Compares pixel iterators for equality.
		/// @param lhs, rhs Iterators to compare.
		/// @pre The iterators must refer to the same top-level bitmap.
		/// @return `true` if the iterators point to the same pixel, `false` otherwise.
		friend bool operator==(const pixel_iterator& lhs, const pixel_iterator& rhs) noexcept;

		/// @brief Returns the distance between two iterators.
		/// @param lhs, rhs Iterators to get the distance between.
		/// @pre The iterators must refer to the same top-level bitmap.
		/// @return Distance between `lhs` and `rhs`.
		friend difference_type operator-(const pixel_iterator& lhs, const pixel_iterator& rhs) noexcept;

		/// @}

	  private:
		/// @brief Pointer to the beginning of the bitmap's pixel data.
		std::byte* m_bitmap_begin;

		/// @brief Pitch of the bitmap in bytes.
		int m_bitmap_pitch;

		/// @brief Width of the bitmap in pixels.
		int m_bitmap_width;

		/// @brief Pixel format of the bitmap.
		pixel_format m_bitmap_format;

		/// @brief Byte offset within the bitmap.
		int m_byte_offset;

		/// @name Observers
		/// @{

		/// @brief Returns the pixel offset from the beginning of the bitmap.
		/// @pre The iterator must not be singular.
		/// @return Pixel offset of the iterator from the beginning of the bitmap.
		[[nodiscard]] difference_type pixel_offset() const noexcept;

		/// @}
	};
} // namespace tr