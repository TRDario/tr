/// @file
/// @brief Provides `tr::texture_target`.

#pragma once
#include <tr/sysgfx/framebuffer.hpp>
#include <tr/sysgfx/texture.hpp>

namespace tr
{
	class render_target;
}

//

namespace tr
{
	/// @ingroup texture
	/// @brief Container for a two-dimensional texture rendering target.
	/// @details
	/// `tr::texture_target` is an extension of `tr::texture` that bundles it together with a `tr::framebuffer` object, modelling a texture
	/// that can be used as a rendering target and sampled at a later time.
	///
	/// The texture object held in a `tr::texture_target` object may be 'empty', i.e. in a state where it is not associated with any actual
	/// texture data. Empty texture objects are in a valid state, but are not compatible with operations on textures that expect texture
	/// data. In the case of `tr::texture_target`, this includes obtaining a render target and rendering to it.
	///
	/// `tr::texture_target` objects are associated with a graphics context and are not allowed to outlive their parent context.
	class texture_target
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty texture target.
		/// @param context Graphics context to create the texture target on.
		/// @param label Label of the texture target.
		[[nodiscard]] explicit texture_target(graphics_context& context, std::string_view label = {}) noexcept;

		/// @brief Constructs an uninitialized texture target.
		/// @param context Graphics context to create the texture target on.
		/// @param size Size of the texture.
		/// @param format Pixel format of the texture.
		/// @param label Label of the texture target.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] texture_target(graphics_context& context, glm::ivec2 size, pixel_format format = pixel_format::rgba32,
									 std::string_view label = {});

		/// @brief Constructs an uninitialized texture target.
		/// @param context Graphics context to create the texture target on.
		/// @param size Size of the texture.
		/// @param label Label of the texture target.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] texture_target(graphics_context& context, glm::ivec2 size, std::string_view label = {});

		/// @brief Constructs a texture target with data uploaded from a bitmap.
		/// @param context Graphics context to create the texture target on.
		/// @param bitmap Bitmap data to copy to the texture.
		/// @param format Pixel format of the texture.
		/// @param label Label of the texture target.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] texture_target(graphics_context& context, sub_bitmap bitmap, std::optional<pixel_format> format = std::nullopt,
									 std::string_view label = {});

		/// @brief Constructs a texture target with data uploaded from a bitmap.
		/// @param context Graphics context to create the texture target on.
		/// @param bitmap Bitmap data to copy to the texture.
		/// @param label Label of the texture target.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] texture_target(graphics_context& context, sub_bitmap bitmap, std::string_view label = {});

		/// @brief Texture targets are not copyable.
		texture_target(const texture_target&) = delete;

		/// @brief Texture targets are not copyable.
		texture_target& operator=(const texture_target&) noexcept = delete;

		/// @brief Constructs a texture target by transferring ownership from another `tr::texture_target`.
		/// @invalidation All texture views, render targets, and bindings previously associated with `rhs` remain valid, but are now
		/// associated with `*this`.
		/// @param rhs Texture target to move from.
		/// @post `rhs` is left empty after the move.
		[[nodiscard]] texture_target(texture_target&& rhs) noexcept = default;

		/// @brief Destroys the currently held texture target and replaces it with one moved from another `tr::texture_target`.
		/// @invalidation
		/// All texture views, render targets, and bindings previously associated with `*this` are invalidated.
		///
		/// All texture views, render targets, and bindings previously associated with `rhs` remain valid, but are now associated with
		/// `*this`.
		/// @param rhs Texture target to move from.
		/// @post `rhs` is left empty after the move.
		/// @return Reference to `*this`.
		texture_target& operator=(texture_target&& rhs) noexcept = default;

		/// @}
		/// @name Element access
		/// @{

		/// @brief Returns a mutable view to the texture.
		/// @return Mutable view to the texture.
		[[nodiscard]] mutable_texture_view view() noexcept;

		/// @brief Returns a view to the texture.
		/// @return View to the texture.
		[[nodiscard]] texture_view view() const noexcept;

		/// @brief Returns a render target spanning the texture.
		/// @pre The texture target must not be empty.
		/// @return Render target spanning the texture.
		[[nodiscard]] render_target target() noexcept;

		/// @brief Returns a mutable view to the texture.
		/// @return Mutable view to the texture.
		[[nodiscard]] operator mutable_texture_view() noexcept;

		/// @brief Returns a view to the texture.
		/// @return View to the texture.
		[[nodiscard]] operator texture_view() const noexcept;

		/// @brief Returns a render target spanning the texture.
		/// @pre The texture target must not be empty.
		/// @return Render target spanning the texture.
		[[nodiscard]] operator render_target() noexcept;

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Allocates the texture and releases the previously held storage.
		/// @param size Size of the texture.
		/// @param format Pixel format of the texture.
		/// @pre Both components of `%size` must be greater than 0.
		/// @invalidation All texture views, render targets, and bindings previously associated with `*this` are invalidated.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Texture holding the previously held storage (may be empty).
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

		/// @brief Sets the label of the texture target.
		/// @param label Label of the texture target.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_label(std::string_view label);

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a reference to the graphics context the texture target is on.
		/// @return Reference to the graphics context the texture target is on.
		[[nodiscard]] graphics_context& context() const noexcept;

		/// @brief Checks whether the texture target has an associated image.
		/// @return `true` if the texture target has an associated image, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept;

		/// @brief Returns the size of the texture target.
		/// @return Size of the texture target.
		[[nodiscard]] glm::ivec2 size() const noexcept;

		/// @brief Returns the pixel format of the texture target.
		/// @return Pixel format of the texture target.
		[[nodiscard]] pixel_format format() const noexcept;

		/// @brief Returns the label of the texture target.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Label of the texture target.
		[[nodiscard]] std::string label() const;

		/// @}

	  private:
		/// @brief Base texture container.
		texture m_texture;

		/// @brief Texture target framebuffer.
		framebuffer m_framebuffer;
	};
} // namespace tr

//

/// @ingroup texture
/// @brief Texture target formatter.
template <>
struct std::formatter<tr::texture_target>
{
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() != context.end() && *context.begin() != '}') {
			throw std::format_error{"Invalid texture target format specification."};
		}
		return context.begin();
	}

	/// @brief Formats a texture target.
	/// @tparam FormatContext Formatting context type.
	/// @param target Texture target to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(const tr::texture_target& target, FormatContext& context) const
	{
		return std::format_to(context.out(), "\"{}\"", target.label());
	}
};