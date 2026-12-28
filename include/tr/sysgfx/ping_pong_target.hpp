/// @file
/// @brief Provides `tr::ping_pong_target`.

#pragma once
#include <tr/sysgfx/texture_target.hpp>

//

namespace tr
{
	/// @ingroup texture
	/// @brief Container for a ping-pong texture rendering target.
	/// @details
	/// `tr::ping_pong_target` models a pair of `tr::texture_target` objects, the "source" and "destination". The source target is readable
	/// and writable, and may be sampled from, while the destination target is write-only and may be rendered to. The targets may be swapped
	/// at any point. This arrangement is useful for certain techniques such as applying post-processing shaders.
	///
	/// The texture objects held in a `tr::ping_pong_target` object may be 'empty', i.e. in a state where they are not associated with any
	/// actual texture data. Empty texture objects are in a valid state, but are not compatible with operations on textures that expect
	/// texture data. In the case of `tr::ping_pong_target`, this includes obtaining a render target and rendering to it.
	///
	/// `tr::texture_target` objects are associated with a graphics context and are not allowed to outlive their parent context.
	class ping_pong_target
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty ping-pong target.
		/// @param context Graphics context to create the ping-pong target on.
		/// @param label Label of the ping-pong target.
		[[nodiscard]] explicit ping_pong_target(graphics_context& context, std::string_view label = {}) noexcept;

		/// @brief Constructs an uninitialized ping-pong target.
		/// @param context Graphics context to create the ping-pong target on.
		/// @param size Initial size of the target textures.
		/// @param format Pixel format of the target textures.
		/// @param label Label of the ping-pong target.
		[[nodiscard]] ping_pong_target(graphics_context& context, glm::ivec2 size, pixel_format format = pixel_format::rgba32,
									   std::string_view label = {});

		/// @brief Constructs an uninitialized ping-pong target.
		/// @param context Graphics context to create the ping-pong target on.
		/// @param size Initial size of the target textures.
		/// @param label Label of the ping-pong target.
		[[nodiscard]] ping_pong_target(graphics_context& context, glm::ivec2 size, std::string_view label);

		/// @brief Ping-pong targets are not copyable.
		ping_pong_target(const ping_pong_target&) = delete;

		/// @brief Ping-pong targets are not copyable.
		ping_pong_target& operator=(const ping_pong_target&) = delete;

		/// @brief Constructs a ping-pong target by transferring ownership from another `tr::ping_pong_target`.
		/// @param rhs Ping-pong target to move from.
		/// @invalidation All texture views, render targets, and bindings previously associated with `rhs` remain valid, but are now
		/// associated with `*this`.
		/// @post `rhs` is left empty after the move.
		[[nodiscard]] ping_pong_target(ping_pong_target&& rhs) noexcept = default;

		/// @brief Destroys the currently held ping-pong target and replaces it with one moved from another `tr::ping_pong_target`.
		/// @param rhs Ping-pong target to move from.
		/// @invalidation
		/// All texture views, render targets, and bindings previously associated with `*this` are invalidated.
		///
		/// All texture views, render targets, and bindings previously associated with `rhs` remain valid, but are now associated with
		/// `*this`.
		/// @post `rhs` is left empty after the move.
		/// @return Reference to `*this`.
		ping_pong_target& operator=(ping_pong_target&& rhs) noexcept = default;

		/// @}
		/// @name Element access
		/// @{

		/// @brief Returns a mutable view to the source target texture.
		/// @return Mutable view to the source target texture.
		[[nodiscard]] mutable_texture_view source() noexcept;

		/// @brief Returns a view to the source target texture.
		/// @return View to the source target texture.
		[[nodiscard]] texture_view source() const noexcept;

		/// @brief Returns the destination render target.
		/// @pre The texture target must not be empty.
		/// @return Destination render target.
		[[nodiscard]] render_target destination() noexcept;

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Allocates the ping-pong target and discards any previous data.
		/// @param size Size of the target textures.
		/// @param format Pixel format of the target textures.
		/// @pre Both components of `%size` must be greater than 0.
		/// @invalidation All texture views, render targets, and bindings previously associated with `*this` are invalidated.
		/// @exceptionsafety If an exception is thrown, `*this` is left in a valid, but unspecified state (basic exception guarantee).
		void allocate(glm::ivec2 size, pixel_format format = pixel_format::rgba32);

		/// @brief Sets the filters used by the target texture samplers.
		/// @param min_filter Minifying filter to use.
		/// @param mag_filter Magnifying filter to use.
		void set_filtering(texture_filter min_filter, texture_filter mag_filter) noexcept;

		/// @brief Sets the wrapping configuration used by the target texture samplers.
		/// @param wrap Wrapping configuration to use.
		void set_wrap(wrap wrap) noexcept;

		/// @brief Sets the border color of the target texture samplers (used when `wrap::border_clamp` is in use).
		/// @param color Border color to use.
		void set_border_color(rgba<float> color) noexcept;

		/// @brief Clears the destination buffer.
		/// @param color Color to clear the destination buffer to.
		void clear_destination(rgba<float> color = rgba<float>{0, 0, 0, 0}) noexcept;

		/// @brief Swaps the source and destination targets.
		/// @invalidation All texture views, render targets, and bindings previously associated with `*this` are invalidated.
		void swap() noexcept;

		/// @brief Sets the label of the ping-pong target.
		/// @param label Label of the ping-pong target.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_label(std::string_view label);

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a reference to the graphics context the ping-pong target is on.
		/// @return Reference to the graphics context the ping-pong target is on.
		[[nodiscard]] graphics_context& context() const noexcept;

		/// @brief Checks whether the ping-pong target has associated images.
		/// @return `true` if the ping-pong target has associated images, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept;

		/// @brief Returns the size of the ping-pong target textures.
		/// @return Size of the ping-pong target textures.
		[[nodiscard]] glm::ivec2 size() const noexcept;

		/// @brief Returns the pixel format of the ping-pong target.
		/// @return Pixel format of the ping-pong target.
		[[nodiscard]] pixel_format format() const noexcept;

		/// @brief Returns the label of the ping-pong target.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Label of the ping-pong target.
		[[nodiscard]] std::string label() const;

		/// @}

	  private:
		/// @brief Source and destination texture targets.
		std::array<texture_target, 2> m_targets;

		/// @brief Index of the source target within `m_targets`.
		usize m_source_index;
	};
} // namespace tr

//

/// @ingroup texture
/// @brief Ping-pong target formatter.
template <>
struct std::formatter<tr::ping_pong_target>
{
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() != context.end() && *context.begin() != '}') {
			throw std::format_error{"Invalid ping-pong target format specification."};
		}
		return context.begin();
	}

	/// @brief Formats a ping-pong target.
	/// @tparam FormatContext Formatting context type.
	/// @param target Ping-pong target to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(const tr::ping_pong_target& target, FormatContext& context) const
	{
		return std::format_to(context.out(), "\"{}\"", target.label());
	}
};