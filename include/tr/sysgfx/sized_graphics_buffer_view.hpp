/// @file
/// @brief Provides `tr::sized_graphics_buffer_view`.

#pragma once
#include <tr/sysgfx/internal/graphics_object_id.hpp>
#include <tr/utility/opt_ref.hpp>

namespace tr
{
	class graphics_context;
} // namespace tr

//

namespace tr
{
	/// @ingroup buffer
	/// @brief Non-owning view to a graphics buffer allocation along with information about the size of the allocation.
	/// @details `tr::sized_graphics_buffer_view` objects act as lightweight references to allocations of graphics buffers managed by
	/// `tr::graphics_buffer` and similar objects, and are intended to be passed around by value.
	/// @invalidation A sized graphics buffer view is invalidated when an operation invalidates the allocation it refers to.
	class sized_graphics_buffer_view
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @cond implementation_details
		/// @brief Constructs a sized graphics buffer view.
		/// @param context Reference to the graphics context the buffer object is on.
		/// @param buffer Handle to an OpenGL buffer object.
		/// @param id ID uniquely identifying the buffer.
		/// @param size Size of the graphics buffer in bytes.
		[[nodiscard]] explicit sized_graphics_buffer_view(graphics_context& context, unsigned int buffer, internal::graphics_object_id id,
														  usize size) noexcept;
		/// @endcond

		/// @brief Constructs a sized graphics buffer view by copying from another sized graphics buffer view.
		/// @details Sized graphics buffer views are trivially copyable.
		/// @param rhs Sized graphics buffer view to copy from.
		[[nodiscard]] constexpr sized_graphics_buffer_view(const sized_graphics_buffer_view& rhs) noexcept = default;

		/// @brief Replaces the sized graphics buffer view with a view to another buffer.
		/// @details Sized graphics buffer views are trivially copyable.
		/// @param rhs Sized graphics buffer view to copy from.
		/// @return Reference to `*this`.
		sized_graphics_buffer_view& operator=(const sized_graphics_buffer_view& rhs) noexcept = default;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a reference to the graphics context the buffer object is on.
		/// @return Reference to the graphics context the buffer object is on.
		[[nodiscard]] graphics_context& context() const noexcept;

		/// @brief Returns the size of the buffer.
		/// @return Size of the buffer in bytes.
		[[nodiscard]] usize size() const noexcept;

		/// @brief Returns the label of the buffer.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Label of the buffer, "<unnamed>", or "<empty>".
		[[nodiscard]] std::string label() const;

		/// @cond gl_interop
		/// @brief Returns a handle to the underlying OpenGL buffer object.
		/// @return Handle to the underlying OpenGL buffer object.
		[[nodiscard]] unsigned int gl_buffer() const noexcept;
		/// @endcond

		/// @cond implementation_details
		/// @brief Returns the ID uniquely identifying the buffer.
		/// @return ID uniquely identifying the buffer.
		[[nodiscard]] internal::graphics_object_id id() const noexcept;
		/// @endcond

		/// @}

	  private:
		/// @brief Reference to the graphics context the buffer object is on.
		opt_ref<graphics_context> m_context;

		/// @brief Handle to an OpenGL buffer object.
		unsigned int m_buffer;

		/// @brief ID uniquely identifying the buffer.
		internal::graphics_object_id m_id;

		/// @brief Size of the buffer in bytes.
		usize m_size;
	};
} // namespace tr

//

/// @ingroup buffer
/// @brief Sized graphics buffer view formatter.
template <>
struct std::formatter<tr::sized_graphics_buffer_view>
{
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() != context.end() && *context.begin() != '}') {
			throw std::format_error{"Invalid graphics buffer format specification."};
		}
		return context.begin();
	}

	/// @brief Formats a sized graphics buffer view.
	/// @tparam FormatContext Formatting context type.
	/// @param buffer Sized graphics buffer view to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(tr::sized_graphics_buffer_view buffer, FormatContext& context) const
	{
		return std::format_to(context.out(), "\"{}\" (ID: {}, BO: {})", buffer.label(), std::to_underlying(buffer.id()),
							  buffer.gl_buffer());
	}
};