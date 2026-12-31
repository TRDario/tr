/// @file
/// @brief Provides `tr::bitmap`.

#pragma once
#include <tr/sysgfx/pixel_format.hpp>
#include <tr/utility/integer.hpp>
#include <tr/utility/rectangle.hpp>
#include <tr/utility/rgba.hpp>
#include <tr/utility/zstring_view.hpp>

struct SDL_Surface;
namespace tr
{
	class const_pixel_iterator;
	class const_pixel_proxy;
	class pixel_iterator;
	class pixel_proxy;
	class sub_bitmap;
} // namespace tr

//

namespace tr
{
	/// @ingroup bitmap
	/// @brief Error thrown when bitmap loading fails.
	class bitmap_load_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an exception.
		/// @param path Path to the bitmap file.
		/// @param details Details of the error.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] bitmap_load_error(std::string_view path, std::string&& details);

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"Bitmap loading error"`.
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Description of the error.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Details of the error.
		[[nodiscard]] std::string_view details() const noexcept override;

		/// @}

	  private:
		/// @brief Description of the error.
		std::string m_description;

		/// @brief Details of the error.
		std::string m_details;
	};

	/// @ingroup bitmap
	/// @brief Error thrown when bitmap saving fails.
	class bitmap_save_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an exception.
		/// @param path Path to the bitmap file.
		/// @param details Details of the error.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] bitmap_save_error(std::string_view path, std::string&& details);

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"Bitmap saving error"`.
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Description of the error.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Details of the error.
		[[nodiscard]] std::string_view details() const noexcept override;

		/// @}

	  private:
		/// @brief Description of the error.
		std::string m_description;

		/// @brief Details of the error.
		std::string m_details;
	};

	//

	/// @ingroup bitmap
	/// @brief Container managing a two-dimensional bitmap image.
	/// @details
	/// `tr::bitmap` objects manage dynamically allocated two-dimensional bitmap images. Unlike `tr::texture`, which stores its texture on
	/// the GPU, `tr::bitmap` images are stored in CPU memory. The pixels of a bitmap are arranged in rows in memory, with the top row going
	/// first. The distance between two rows of pixels is defined by the pitch of the bitmap, which need not be stored entirely contiguously
	/// in memory. Pixels are stored contiguously within a row and are stored in a uniform format. Bitmaps do not necessarily have to own
	/// their pixel data, and may instead serve as a view for data managed outside of the object.
	///
	/// `tr::bitmap` objects may be 'empty', i.e. in a state where they do not actually represent any bitmap. They remain fully usable in
	/// this state, though some operations are meaningless for such objects.
	///
	/// The pixels of a bitmap can be iterated through. When iterated with one-dimensional offsets, the pixels are iterated
	/// left-to-right, top-to-bottom. Bitmaps model a random access range.
	/// @invalidation A bitmap with unowned pixel data is invalidated when an operation invalidates any of its pixel data.
	class bitmap
	{
	  public:
		/// @name Container traits
		/// @{

		/// @brief Reference type used by the bitmap.
		using reference = pixel_proxy;

		/// @brief Constant reference type used by the bitmap.
		using const_reference = const_pixel_proxy;

		/// @brief Iterator type used by the bitmap.
		using iterator = pixel_iterator;

		/// @brief Constant iterator type used by the bitmap.
		using const_iterator = const_pixel_iterator;

		/// @}
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty bitmap.
		[[nodiscard]] explicit bitmap() noexcept = default;

		/// @cond sdl_interop
		/// @brief Constructs a bitmap by taking ownership of an SDL surface pointer.
		/// @param surface SDL surface pointer to take ownership of.
		/// @pre `surface` must be in a pixel format mappable to `tr::pixel_format`.
		[[nodiscard]] explicit bitmap(SDL_Surface* surface) noexcept;
		/// @endcond

		/// @brief Constructs a blank bitmap.
		/// @param size Size of the bitmap.
		/// @param format Pixel format of the bitmap.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @post If `%size` is such that the constructed bitmap is empty, `format()` is not required to match `%format`.
		[[nodiscard]] explicit bitmap(glm::ivec2 size, pixel_format format = pixel_format::rgba32);

		/// @brief Constructs a non-owning bitmap over pixel data.
		/// @param data Pointer to the pixel data.
		/// @param pitch Pitch of the pixel data.
		/// @param size Size of the bitmap.
		/// @param format Format of the bitmap.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @post If `%size` is such that the constructed bitmap is empty, `format()` and `pitch()` are not required to match `%format` and
		/// `%pitch`.
		[[nodiscard]] bitmap(std::byte* data, int pitch, glm::ivec2 size, pixel_format format);

		/// @brief Constructs a bitmap by cloning another bitmap.
		/// @param bitmap Source bitmap to copy from.
		/// @param format Pixel format of the bitmap.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @post If `bitmap` is such that the constructed bitmap is empty, `format()` is not required to match `%format`.
		[[nodiscard]] explicit bitmap(const bitmap& bitmap, pixel_format format = pixel_format::rgba32);

		/// @brief Constructs a bitmap by cloning a sub-bitmap.
		/// @param source Source sub-bitmap to copy from.
		/// @param format Pixel format of the bitmap.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @post If `source` is such that the constructed bitmap is empty, `format()` is not required to match `%format`.
		[[nodiscard]] explicit bitmap(sub_bitmap source, pixel_format format = pixel_format::rgba32);

		/// @brief Bitmaps are not implicitly copy-assignable.
		bitmap& operator=(const bitmap&) = delete;

		/// @brief Constructs a bitmap by moving the contents of `rhs`.
		/// @param rhs Bitmap to move from.
		/// @invalidation All sub-bitmaps, references or iterators to pixel data previously associated with `rhs` stay valid, but are now
		/// associated with `*this`.
		/// @post `rhs` is left empty after the move.
		[[nodiscard]] bitmap(bitmap&& rhs) noexcept = default;

		/// @brief Replaces the contents of the bitmap with those moved from `rhs`.
		/// @param rhs Bitmap to move from.
		/// @invalidation
		/// All sub-bitmaps, references or iterators to pixel data previously associated with `*this` are invalidated.
		///
		/// All sub-bitmaps, references or iterators to pixel data previously associated with `rhs` stay valid, but are now associated with
		/// `*this`.
		/// @post `rhs` is left empty after the move.
		/// @return Reference to `*this`.
		bitmap& operator=(bitmap&& rhs) noexcept = default;

		/// @}
		/// @name Element access
		/// @{

		/// @brief Returns a mutable proxy to a pixel of the bitmap.
		/// @param x, y Position of the pixel within the bitmap.
		/// @pre The pixel must be within the bounds of the bitmap.
		/// @return Reference to a pixel of the bitmap.
		[[nodiscard]] reference operator[](int x, int y) noexcept;

		/// @brief Returns a mutable proxy to a pixel of the bitmap.
		/// @param pos Position of the pixel within the bitmap.
		/// @pre The pixel must be within the bounds of the bitmap.
		/// @return Reference to a pixel of the bitmap.
		[[nodiscard]] reference operator[](glm::ivec2 pos) noexcept;

		/// @brief Returns an immutable proxy to a pixel of the bitmap.
		/// @param x, y Position of the pixel within the bitmap.
		/// @pre The pixel must be within the bounds of the bitmap.
		/// @return Reference to a pixel of the bitmap.
		[[nodiscard]] const_reference operator[](int x, int y) const noexcept;

		/// @brief Returns an immutable proxy to a pixel of the bitmap.
		/// @param pos Position of the pixel within the bitmap.
		/// @pre The pixel must be within the bounds of the bitmap.
		/// @return Reference to a pixel of the bitmap.
		[[nodiscard]] const_reference operator[](glm::ivec2 pos) const noexcept;

		/// @brief Returns a pointer to the raw data of the bitmap.
		/// @return Pointer to the raw data of the bitmap.
		[[nodiscard]] std::byte* data() noexcept;

		/// @brief Returns a pointer to the raw data of the bitmap.
		/// @return Pointer to the raw data of the bitmap.
		[[nodiscard]] const std::byte* data() const noexcept;

		/// @brief Returns a sub-bitmap spanning the entire bitmap.
		/// @return Sub-bitmap spanning the entire bitmap.
		[[nodiscard]] operator sub_bitmap() const noexcept;

		/// @}
		/// @name Iterators
		/// @{

		/// @brief Returns a mutable iterator to the beginning of the bitmap.
		/// @return Iterator to the beginning of the bitmap.
		[[nodiscard]] iterator begin() noexcept;

		/// @brief Returns an immutable iterator to the beginning of the bitmap.
		/// @return Iterator to the beginning of the bitmap.
		[[nodiscard]] const_iterator begin() const noexcept;

		/// @brief Returns an immutable iterator to the beginning of the bitmap.
		/// @return Iterator to the beginning of the bitmap.
		[[nodiscard]] const_iterator cbegin() const noexcept;

		/// @brief Returns a mutable iterator to one past the end of the bitmap.
		/// @return Iterator to the end of the bitmap.
		[[nodiscard]] iterator end() noexcept;

		/// @brief Returns an immutable iterator to one past the end of the bitmap.
		/// @return Iterator to the end of the bitmap.
		[[nodiscard]] const_iterator end() const noexcept;

		/// @brief Returns an immutable iterator to one past the end of the bitmap.
		/// @return Iterator to the end of the bitmap.
		[[nodiscard]] const_iterator cend() const noexcept;

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Blits a sub-bitmap to the bitmap.
		/// @param tl Top-left corner of the target region.
		/// @param source Source sub-bitmap to blit.
		/// @pre The target region must be entirely within the bounds of the bitmap.
		void blit(glm::ivec2 tl, sub_bitmap source) noexcept;

		/// @brief Fills a region of the bitmap with a solid color.
		/// @param region Region of the bitmap to fill.
		/// @param color Color to fill the region with.
		/// @pre The target region must be entirely within the bounds of the bitmap.
		void fill(rectangle<int> region, rgba<u8> color) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Checks whether the bitmap has no pixels.
		/// @return `true` if the bitmap has no pixels, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept;

		/// @brief Returns the size of the bitmap.
		/// @return Size of the bitmap.
		[[nodiscard]] glm::ivec2 size() const noexcept;

		/// @brief Returns the format of the bitmap.
		/// @return Format of the bitmap.
		[[nodiscard]] pixel_format format() const noexcept;

		/// @brief Returns the pitch of the bitmap.
		/// @return Pitch of the bitmap.
		[[nodiscard]] int pitch() const noexcept;

		/// @cond sdl_interop
		/// @brief Returns a pointer to the underlying SDL surface.
		/// @return Pointer to the underlying SDL surface.
		[[nodiscard]] SDL_Surface* sdl_surface() const noexcept;
		/// @endcond

		/// @}
		/// @name Operations
		/// @{

		/// @brief Returns a sub-bitmap of the bitmap.
		/// @param region Region of the bitmap to create a sub-bitmap of.
		/// @pre `region` must be entirely within the bounds of the bitmap.
		/// @return Sub-bitmap spanning a region of the bitmap.
		[[nodiscard]] sub_bitmap sub(rectangle<int> region) const noexcept;

		/// @brief Saves the bitmap to a .png file.
		/// @param path Path to the bitmap file.
		/// @exception bitmap_save_error If saving the bitmap to file failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void save(const std::filesystem::path& path) const;

		/// @}

	  private:
		/// @brief SDL surface deleter.
		struct sdl_surface_deleter
		{
			/// @brief Destroys an SDL surface.
			/// @param surface Pointer to the surface.
			static void operator()(SDL_Surface* surface) noexcept;
		};

		/// @brief Managed pointer to an SDL surface.
		std::unique_ptr<SDL_Surface, sdl_surface_deleter> m_surface;
	};

	//

	/// @ingroup bitmap
	/// @brief Constructs a bitmap with the missing texture checkerboard pattern.
	/// @param size Size of the bitmap.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return Missing texture bitmap.
	[[nodiscard]] bitmap create_checkerboard(glm::ivec2 size);

	/// @ingroup bitmap
	/// @brief Loads an embedded bitmap file.
	/// @param data Bitmap data.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return Loaded bitmap.
	[[nodiscard]] bitmap load_embedded_bitmap(std::span<const std::byte> data);

	/// @ingroup bitmap
	/// @brief Loads an embedded bitmap file.
	/// @tparam Range Bitmap data range type.
	/// @param range Bitmap data range.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return Loaded bitmap.
	template <std::ranges::contiguous_range Range>
	[[nodiscard]] bitmap load_embedded_bitmap(Range&& range)
	{
		return load_embedded_bitmap(std::span<const std::byte>{range_bytes(range)});
	}

	/// @ingroup bitmap
	/// @brief Loads a bitmap from file (BMP/PNG/QOI).
	/// @param path Path to the bitmap file.
	/// @exception file_not_found If the bitmap was not found.
	/// @exception bitmap_load_error If the bitmap loading failed.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return Loaded bitmap.
	[[nodiscard]] bitmap load_bitmap_file(const std::filesystem::path& path);
} // namespace tr