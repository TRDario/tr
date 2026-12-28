/// @file
/// @brief Provides `tr::render_target`.

#pragma once
#include <tr/utility/integer.hpp>
#include <tr/utility/rectangle.hpp>
#include <tr/utility/ref.hpp>

namespace tr
{
	class framebuffer;
	class graphics_context;
	namespace internal
	{
		enum class graphics_object_id : u32;
	}
} // namespace tr

//

namespace tr
{
	/// @ingroup render_target
	/// @brief Non-owning view to a generic render target.
	/// @details
	/// A render target is made up of a reference to a framebuffer object along with a defined viewport and scissor box. Altogether this
	/// defines a rectangular region of one or more buffers and/or textures to which rendering is done. The viewport and scissor box are
	/// anchored to the top-left of the framebuffer, and positive y is down.
	///
	/// `tr::render_target` objects act as lightweight references to render targets, and are intended to be passed around by value.
	///
	/// There is no such thing as an 'empty' render target view and creating a view over an empty framebuffer is not valid.
	/// @invalidation A render target is invalidated when an operation invalidates the framebuffer it refers to, or when an attachment on
	/// the framebuffer is modified.
	class render_target
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @cond implementation_details
		/// @brief Constructs a render target.
		/// @param context Graphics context of the render target.
		/// @param framebuffer_id ID uniquely identifying the framebuffer of the render target.
		/// @param framebuffer_handle Handle to the OpenGL framebuffer object of the render target.
		/// @param framebuffer_height Height of the framebuffer of the render target.
		/// @param viewport Viewport of the render target.
		/// @param scissor_box Scissor box of the render target.
		[[nodiscard]] render_target(const graphics_context& context, internal::graphics_object_id framebuffer_id,
									unsigned int framebuffer_handle, int framebuffer_height, rectangle<u16> viewport,
									rectangle<u16> scissor_box) noexcept;
		/// @endcond

		/// @brief Constructs a backbuffer render target.
		/// @details This is equivalent to calling `context.backbuffer()`.
		/// @param context Graphics context to create a backbuffer render target for.
		[[nodiscard]] explicit render_target(const graphics_context& context) noexcept;

		/// @brief Constructs a framebuffer render target.
		/// @param framebuffer Framebuffer the render target is on.
		/// @param framebuffer_size Size of the framebuffer the render target is on.
		/// @pre `framebuffer` must not be empty.
		[[nodiscard]] render_target(const framebuffer& framebuffer, glm::ivec2 framebuffer_size) noexcept;

		/// @brief Constructs a framebuffer render target.
		/// @param framebuffer Framebuffer the render target is on.
		/// @param framebuffer_height Height of the framebuffer the render target is on.
		/// @param viewport Viewport of the framebuffer.
		/// @param scissor_box Scissor box of the framebuffer.
		/// @pre `framebuffer` must not be empty.
		[[nodiscard]] render_target(const framebuffer& framebuffer, int framebuffer_height, rectangle<u16> viewport,
									rectangle<u16> scissor_box) noexcept;

		/// @brief Constructs a render target by copying another render target.
		/// @details Render targets are trivially copyable.
		/// @param rhs Render target to copy from.
		[[nodiscard]] render_target(const render_target& rhs) noexcept = default;

		/// @brief Replaces the render target with a copy of another render target.
		/// @details Render targets are trivially copyable.
		/// @param rhs Render target to copy from.
		/// @return Reference to `*this`.
		render_target& operator=(const render_target& rhs) noexcept = default;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a reference to the graphics context the render target is on.
		/// @return Reference to the graphics context the render target is on.
		[[nodiscard]] const graphics_context& context() const noexcept;

		/// @brief Returns the size of the render target's viewport.
		/// @return Size of the render target's viewport.
		[[nodiscard]] glm::ivec2 size() const noexcept;

		/// @brief Returns the viewport rectangle of the render target within the target framebuffer.
		/// @return Viewport rectangle of the render target within the target framebuffer.
		[[nodiscard]] rectangle<u16> viewport() const noexcept;

		/// @brief Returns the scissor box rectangle of the render target within the target framebuffer.
		/// @return Scissor box rectangle of the render target within the target framebuffer.
		[[nodiscard]] rectangle<u16> scissor_box() const noexcept;

		/// @brief Returns the label of the render target's framebuffer.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Label of the render target's framebuffer, or "<unnamed>".
		[[nodiscard]] std::string label() const;

		/// @cond implementation_details

		/// @brief Returns the ID uniquely identifying the framebuffer of the render target.
		/// @return ID uniquely identifying the framebuffer of the render target.
		[[nodiscard]] internal::graphics_object_id framebuffer_id() const noexcept;

		/// @brief Returns the handle to the OpenGL framebuffer object of the render target.
		/// @return Handle to the OpenGL framebuffer object of the render target.
		[[nodiscard]] unsigned int gl_framebuffer() const noexcept;

		/// @brief Returns the height of the framebuffer the render target is on.
		/// @return Height of the framebuffer the render target is on.
		[[nodiscard]] int framebuffer_height() const noexcept;
		/// @endcond

		/// @}
		/// @name Operations
		/// @{

		/// @brief Returns a new render target with a cropped viewport and full scissor box.
		/// @param viewport Viewport of the render target.
		/// @pre The viewport must be entirely within the bounds of the render target.
		/// @return Cropped render target.
		[[nodiscard]] render_target cropped(rectangle<u16> viewport) const noexcept;

		/// @brief Returns a new render target with the same viewport and a different scissor box.
		/// @param scissor_box Scissor box of the render target.
		/// @pre The scissor box must be entirely within the bounds of the render target.
		/// @return Render target with a different scissor box.
		[[nodiscard]] render_target scissored(rectangle<u16> scissor_box) const noexcept;

		/// @}

	  private:
		/// @brief Reference to the graphics context the render target is on.
		ref<const graphics_context> m_context;

		/// @brief ID uniquely identifying the framebuffer of the render target.
		internal::graphics_object_id m_framebuffer_id;

		/// @brief Handle to the OpenGL framebuffer object of the render target.
		unsigned int m_framebuffer_handle;

		/// @brief Height of the framebuffer of the render target.
		int m_framebuffer_height;

		/// @brief Viewport of the render target.
		rectangle<u16> m_viewport;

		/// @brief Scissor box of the render target.
		rectangle<u16> m_scissor_box;
	};
} // namespace tr

//

/// @ingroup render_target
/// @brief Render target formatter.
template <>
struct std::formatter<tr::render_target>
{
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() != context.end() && *context.begin() != '}') {
			throw std::format_error{"Invalid render target format specification."};
		}
		return context.begin();
	}

	/// @brief Formats a render target.
	/// @tparam FormatContext Formatting context type.
	/// @param render_target Render target to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(const tr::render_target& render_target, FormatContext& context) const
	{
		return std::format_to(context.out(), "\"{}\" (ID: {}, FBO: {})", render_target.label(),
							  std::to_underlying(render_target.framebuffer_id()), render_target.gl_framebuffer());
	}
};