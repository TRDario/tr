/// @file
/// @brief Provides `tr::texture`.

#pragma once
#include <tr/sysgfx/pixel_format.hpp>
#include <tr/utility/rectangle.hpp>
#include <tr/utility/ref.hpp>
#include <tr/utility/rgba.hpp>
#include <tr/utility/unique_handle.hpp>

namespace tr
{
	class graphics_context;
	class mutable_texture_view;
	class sub_bitmap;
	class texture_view;
} // namespace tr

//

namespace tr
{
	/// @ingroup texture
	/// @brief Texture mipmapping configuration.
	enum class mipmaps : bool
	{
		/// @brief Disabled texture mipmapping.
		disabled,

		/// @brief Enabled texture mipmapping.
		enabled
	};

	/// @ingroup texture
	/// @brief Texture wrapping configuration.
	enum class wrap
	{
		/// @brief Repeated texture wrapping.
		/// @hideinitializer
		repeat = 0x2901,

		/// @brief Repeated and mirrored texture wrapping.
		/// @hideinitializer
		mirror_repeat = 0x8370,

		/// @brief Texture edge pixel wrapping.
		/// @hideinitializer
		edge_clamp = 0x812F,

		/// @brief Texture border color wrapping.
		/// @hideinitializer
		border_clamp = 0x812D
	};

	/// @ingroup texture
	/// @brief Texture filter configuration.
	enum class texture_filter
	{
		/// @brief The value of the texture element that is nearest to the specified texture coordinates is used.
		/// @hideinitializer
		nearest = 0x2600,

		/// @brief The average of the four texture elements that are closest to the specified texture coordinates is used.
		/// @hideinitializer
		bilinear = 0x2601
	};

	//

	/// @ingroup texture
	/// @brief Container for a two-dimensional texture accessible to shaders.
	/// @details
	/// While `tr::bitmap` is a container for two-dimensional image data in main memory, `tr::texture` is a container for two-dimensional
	/// image data stored on the graphics device. This texture data is then able to be set on a shader sampler uniform location and sampled
	/// during the rendering process. No two `tr::texture` objects may represent the same texture object.
	///
	/// The texture object held in a `tr::texture` object may be 'empty', i.e. in a state where it is not associated with any actual texture
	/// data. Empty texture objects are in a valid state, but are not compatible with operations on textures that expect texture data.
	///
	/// `tr::texture` objects are associated with a graphics context and are not allowed to outlive their parent context.
	class texture
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty texture.
		/// @param context Graphics context to create the texture on.
		/// @param label Label of the texture.
		[[nodiscard]] explicit texture(graphics_context& context, std::string_view label = {}) noexcept;

		/// @brief Constructs an uninitialized texture.
		/// @param context Graphics context to create the texture on.
		/// @param size Size of the texture.
		/// @param format Pixel format of the texture.
		/// @param label Label of the texture.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] texture(graphics_context& context, glm::ivec2 size, pixel_format format = pixel_format::rgba32,
							  std::string_view label = {});

		/// @brief Constructs an uninitialized texture.
		/// @param context Graphics context to create the texture on.
		/// @param size Size of the texture.
		/// @param label Label of the texture.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] texture(graphics_context& context, glm::ivec2 size, std::string_view label);

		/// @brief Constructs a texture with data uploaded from a bitmap.
		/// @param context Graphics context to create the texture on.
		/// @param bitmap Bitmap data to copy to the texture.
		/// @param format Pixel format of the texture.
		/// @param label Label of the texture.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] texture(graphics_context& context, sub_bitmap bitmap, std::optional<pixel_format> format = std::nullopt,
							  std::string_view label = {});

		/// @brief Constructs a texture with data uploaded from a bitmap.
		/// @param context Graphics context to create the texture on.
		/// @param bitmap Bitmap data to copy to the texture.
		/// @param label Label of the texture.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] texture(graphics_context& context, sub_bitmap bitmap, std::string_view label);

		/// @brief Textures are not copyable.
		texture(const texture&) = delete;

		/// @brief Textures are not copyable.
		texture& operator=(const texture&) = delete;

		/// @brief Constructs a texture by transferring ownership from another `tr::texture`.
		/// @invalidation All texture views and bindings previously associated with `rhs` remain valid, but are now associated with `*this`.
		/// @param rhs Texture to move from.
		/// @post `rhs` is left empty after the move.
		[[nodiscard]] texture(texture&& rhs) noexcept;

		/// @brief Destroys the currently held texture and replaces it with one moved from another `tr::texture`.
		/// @invalidation
		/// All texture views and bindings previously associated with `*this` are invalidated.
		///
		/// All texture views and bindings previously associated with `rhs` remain valid, but are now associated with `*this`.
		/// @param rhs Texture to move from.
		/// @post `rhs` is left empty after the move.
		/// @return Reference to `*this`.
		texture& operator=(texture&& rhs) noexcept;

		/// @}
		/// @name Element access
		/// @{

		/// @brief Returns a mutable view to the texture.
		/// @return Mutable view to the texture.
		[[nodiscard]] mutable_texture_view view() noexcept;

		/// @brief Returns a view to the texture.
		/// @return View to the texture.
		[[nodiscard]] texture_view view() const noexcept;

		/// @brief Returns a mutable view to the texture.
		/// @return Mutable view to the texture.
		[[nodiscard]] operator mutable_texture_view() noexcept;

		/// @brief Returns a view to the texture.
		/// @return View to the texture.
		[[nodiscard]] operator texture_view() const noexcept;

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Allocates the texture and releases the previously held storage as a new texture.
		/// @param size Size of the texture.
		/// @param format Pixel format of the texture.
		/// @pre Both components of `%size` must be greater than 0.
		/// @invalidation All texture views and bindings previously associated with `*this` are invalidated.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Previously held storage as a new texture.
		texture allocate(glm::ivec2 size, pixel_format format = pixel_format::rgba32);

		/// @brief Sets the filters used by the texture sampler.
		/// @param min_filter Minifying filter to use.
		/// @param mag_filter Magnifying filter to use.
		void set_filtering(texture_filter min_filter, texture_filter mag_filter) noexcept;

		/// @brief Sets the wrapping configuration used by the texture sampler.
		/// @param wrap Wrapping configuration to use.
		void set_wrap(wrap wrap) noexcept;

		/// @brief Sets the border color of the texture sampler (used when `wrap::border_clamp` is in use).
		/// @param color Border color to use.
		void set_border_color(rgba<float> color) noexcept;

		/// @brief Clears the texture.
		/// @param color Color to clear the texture to.
		void clear(rgba<float> color = {0, 0, 0, 0}) noexcept;

		/// @brief Clears a region of the texture.
		/// @param region Region of the texture to clear.
		/// @param color Color to clear the texture region to.
		/// @pre The target region must be entirely within the bounds of the destination texture.
		void clear_region(rectangle<int> region, rgba<float> color = {0, 0, 0, 0}) noexcept;

		/// @brief Copies a region from another texture.
		/// @param tl Top-left corner of the copied region within the target texture.
		/// @param src Source texture view.
		/// @param region Region from the texture to copy.
		/// @pre
		/// `src` must not be empty.
		///
		/// The target region must be entirely within the bounds of the destination texture.
		void copy_region(glm::ivec2 tl, texture_view src, rectangle<int> region) noexcept;

		/// @brief Sets a region of the texture.
		/// @details If `bitmap` is empty, this function does nothing.
		/// @param tl Top-left corner of the copied region within the target texture.
		/// @param bitmap Bitmap data to copy to the texture.
		/// @pre The target region must be entirely within the bounds of the destination texture.
		void set_region(glm::ivec2 tl, sub_bitmap bitmap) noexcept;

		/// @brief Sets the label of the texture.
		/// @param label Label of the texture.
		void set_label(std::string_view label) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a reference to the graphics context the texture is on.
		/// @return Reference to the graphics context the texture is on.
		[[nodiscard]] graphics_context& context() const noexcept;

		/// @brief Checks whether the texture has an associated image.
		/// @return `true` if the texture has an associated image, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept;

		/// @brief Returns the size of the texture.
		/// @return Size of the texture.
		[[nodiscard]] glm::ivec2 size() const noexcept;

		/// @brief Returns the pixel format of the texture.
		/// @return Pixel format of the texture.
		[[nodiscard]] pixel_format format() const noexcept;

		/// @brief Returns the label of the texture.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Label of the texture.
		[[nodiscard]] std::string label() const;

		/// @cond gl_interop
		/// @brief Returns a handle to the underlying OpenGL texture.
		/// @return Handle to the underlying OpenGL texture.
		[[nodiscard]] unsigned int gl_texture() const noexcept;
		/// @endcond

		/// @}

	  private:
		/// @brief OpenGL texture deleter.
		struct gl_texture_deleter
		{
			/// @brief Reference to the graphics context the texture is on.
			ref<graphics_context> context;

			//

			/// @brief Destroys a texture.
			/// @param handle OpenGL texture handle.
			void operator()(unsigned int texture) const noexcept;
		};

		//

		/// @brief Managed handle to an OpenGL texture.
		mutable unique_handle<unsigned int, 0, gl_texture_deleter> m_texture;

		/// @brief Pixel format of the texture.
		pixel_format m_format;

		/// @brief Size of the texture.
		glm::ivec2 m_size;

		//

		/// @brief Constructs a released texture.
		/// @param context Graphics context the texture is on.
		/// @param handle Handle to the OpenGL texture.
		/// @param size Cached size of the texture.
		[[nodiscard]] texture(graphics_context& context, unsigned int handle, pixel_format pixel_format, glm::ivec2 size) noexcept;
	};
} // namespace tr

//

/// @ingroup texture
/// @brief Texture formatter.
template <>
struct std::formatter<tr::texture>
{
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() != context.end() && *context.begin() != '}') {
			throw std::format_error{"Invalid texture format specification."};
		}
		return context.begin();
	}

	/// @brief Formats a texture.
	/// @tparam FormatContext Formatting context type.
	/// @param texture Texture to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(const tr::texture& texture, FormatContext& context) const
	{
		return std::format_to(context.out(), "\"{}\" (OpenGL ID: {})", texture.label(), texture.gl_texture());
	}
};