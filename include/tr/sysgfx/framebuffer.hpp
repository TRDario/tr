/// @file
/// @brief Provides `tr::framebuffer`.

#pragma once
#include <tr/sysgfx/internal/graphics_object_id.hpp>
#include <tr/utility/ref.hpp>
#include <tr/utility/unique_handle.hpp>

namespace tr
{
	class graphics_context;
	class texture_view;
} // namespace tr

//

namespace tr
{
	/// @ingroup render_target
	/// @brief Object representing a framebuffer object.
	/// @details
	/// A framebuffer is a collection of references to buffers used as a destination for rendering. The default framebuffer is used to
	/// render to the screen, while custom framebuffer objects managed by this class may have arbitrary textures attached to them as render
	/// targets.
	///
	/// `tr::framebuffer` objects manage framebuffer objects. No two `tr::framebuffer` objects may represent the same framebuffer.
	/// `tr::render_target` objects may be used to refer to existing framebuffers without ownership semantics along with viewport and
	/// scissor box information to provide an abstract target for drawing operations.
	///
	/// `tr::framebuffer` objects are associated with a graphics context and are not allowed to outlive their parent context.
	class framebuffer
	{
	  public:
		/// @brief Framebuffer attachment point identifier.
		enum class attachment
		{
			/// @brief First color attachment.
			/// @hideinitializer
			color0 = 36064,

			/// @brief Second color attachment.
			color1,

			/// @brief Third color attachment.
			color2,

			/// @brief Fourth color attachment.
			color3,

			/// @brief Fifth color attachment.
			color4,

			/// @brief Sixth color attachment.
			color5,

			/// @brief Seventh color attachment.
			color6,

			/// @brief Eighth color attachment.
			color7,

			/// @brief Depth attachment.
			/// @hideinitializer
			depth = 36096,

			/// @brief Stencil attachment.
			/// @hideinitializer
			stencil = 36128,
		};

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a framebuffer.
		/// @param context Graphics context to create the framebuffer on.
		/// @param label Initial label of the framebuffer.
		[[nodiscard]] explicit framebuffer(graphics_context& context, std::string_view label = {}) noexcept;

		/// @brief Framebuffers are not copyable.
		framebuffer(const framebuffer&) = delete;

		/// @brief Framebuffers are not copyable.
		framebuffer& operator=(const framebuffer&) = delete;

		/// @brief Constructs a framebuffer by moving the contents of `rhs`.
		/// @param rhs Framebuffer to move from.
		/// @invalidation All render targets and bindings previously associated with `rhs` remain valid, but are now associated with
		/// `*this`.
		/// @post `rhs` holds a newly created framebuffer after the move.
		[[nodiscard]] framebuffer(framebuffer&& rhs) noexcept = default;

		/// @brief Replaces the framebuffer with one moved from `rhs`.
		/// @param rhs Framebuffer to move from.
		/// @invalidation
		/// All render targets and bindings previously associated with `*this` are invalidated.
		///
		/// All render targets and bindings previously associated with `rhs` remain valid, but are now associated with `*this`.
		/// @post `rhs` holds a newly created framebuffer after the move.
		/// @return Reference to `*this`.
		framebuffer& operator=(framebuffer&& rhs) noexcept = default;

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Attaches a texture to the framebuffer.
		/// @param attachment Attachment point to set the texture on.
		/// @param texture Texture to attach to the framebuffer.
		void attach(attachment attachment, texture_view texture) noexcept;

		/// @brief Detaches whatever is on the specified attachment point.
		/// @param attachment Attachment point to clear.
		void detach(attachment attachment) noexcept;

		/// @brief Sets the label of the framebuffer.
		/// @param label Label of the framebuffer.
		void set_label(std::string_view label) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a reference to the graphics context the framebuffer is on.
		/// @return Reference to the graphics context the framebuffer is on.
		[[nodiscard]] graphics_context& context() const noexcept;

		/// @brief Returns the label of the framebuffer.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Label of the framebuffer, or "<unnamed>".
		[[nodiscard]] std::string label() const;

		/// @cond gl_interop
		/// @brief Returns a handle to the underlying OpenGL framebuffer object.
		/// @return Handle to the underlying OpenGL framebuffer object.
		[[nodiscard]] unsigned int gl_framebuffer() const noexcept;
		/// @endcond

		/// @cond implementation_details
		/// @brief Returns the ID uniquely identifying the framebuffer.
		/// @return ID uniquely identifying the framebuffer.
		[[nodiscard]] internal::graphics_object_id id() const noexcept;
		/// @endcond

		/// @}

	  private:
		/// @brief OpenGL framebuffer object deleter.
		struct gl_framebuffer_object_deleter
		{
			/// @brief Reference to the graphics context the framebuffer is on.
			ref<graphics_context> context;

			/// @brief ID uniquely identifying the framebuffer.
			unique_handle<internal::graphics_object_id, internal::graphics_object_id::invalid> id{internal::generate_graphics_object_id()};

			/// @name Operations
			/// @{

			/// @brief Destroys a framebuffer object.
			/// @param handle OpenGL framebuffer object handle.
			void operator()(unsigned int handle) const noexcept;

			/// @}
		};

		//

		/// @brief Managed handle to an OpenGL framebuffer object.
		mutable unique_handle<unsigned int, 0, gl_framebuffer_object_deleter> m_framebuffer;
	};
} // namespace tr

//

/// @ingroup render_target
/// @brief Framebuffer formatter.
template <>
struct std::formatter<tr::framebuffer>
{
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() != context.end() && *context.begin() != '}') {
			throw std::format_error{"Invalid framebuffer format specification."};
		}
		return context.begin();
	}

	/// @brief Formats a framebuffer.
	/// @tparam FormatContext Formatting context type.
	/// @param framebuffer Framebuffer to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(const tr::framebuffer& framebuffer, FormatContext& context) const
	{
		return std::format_to(context.out(), "\"{}\" (ID: {}, FBO: {})", framebuffer.label(), std::to_underlying(framebuffer.id()),
							  framebuffer.gl_framebuffer());
	}
};