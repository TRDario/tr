/// @file
/// @brief Provides `tr::vertex_buffer_view`.

#pragma once
#include <tr/sysgfx/internal/graphics_object_id.hpp>
#include <tr/utility/ref.hpp>
#ifdef TR_ENABLE_CHECKED_GRAPHICS
#include <tr/sysgfx/vertex_attribute.hpp>
#endif

namespace tr
{
	class graphics_context;
} // namespace tr

//

namespace tr
{
	/// @ingroup buffer
	/// @brief Non-owning view to a vertex buffer allocation.
	/// @details `tr::vertex_buffer_view` objects act as lightweight references to allocations of vertex buffers managed by
	/// `tr::graphics_buffer` and similar objects, and are intended to be passed around by value.
	/// @invalidation A vertex buffer view is invalidated when an operation invalidates the allocation it refers to.
	class vertex_buffer_view
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @cond implementation_details
#ifdef TR_ENABLE_CHECKED_GRAPHICS
		/// @brief Constructs a vertex buffer view.
		/// @param context Reference to the graphics context the vertex buffer is on.
		/// @param buffer Handle to an OpenGL buffer object.
		/// @param id ID uniquely identifying the buffer.
		/// @param offset Beginning offset within the buffer in bytes.
		/// @param stride Distance between consecutive elements within the buffer in bytes.
		/// @param vertex_attributes Vertex attributes of the type associated with the buffer. May be empty for an untyped buffer.
		[[nodiscard]] vertex_buffer_view(graphics_context& context, unsigned int buffer, internal::graphics_object_id id, u32 offset,
										 u32 stride, std::span<const vertex_attribute> vertex_attributes) noexcept;
#else
		/// @brief Constructs a vertex buffer view.
		/// @param context Reference to the graphics context the vertex buffer is on.
		/// @param buffer Handle to an OpenGL buffer object.
		/// @param id ID uniquely identifying the buffer.
		/// @param offset Beginning offset within the buffer in bytes.
		/// @param stride Distance between consecutive elements within the buffer in bytes.
		[[nodiscard]] vertex_buffer_view(graphics_context& context, unsigned int buffer, internal::graphics_object_id id, u32 offset,
										 u32 stride) noexcept;
#endif
		/// @endcond

		/// @brief Constructs a vertex buffer view by copying from another vertex buffer view.
		/// @details Vertex buffer views are trivially copyable.
		/// @param rhs Vertex buffer view to copy from.
		[[nodiscard]] constexpr vertex_buffer_view(const vertex_buffer_view& rhs) noexcept = default;

		/// @brief Replaces the vertex buffer view with a view to another vertex buffer.
		/// @details Vertex buffer views are trivially copyable.
		/// @param rhs Vertex buffer view to copy from.
		/// @return Reference to `*this`.
		vertex_buffer_view& operator=(const vertex_buffer_view& rhs) noexcept = default;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a reference to the graphics context the buffer object is on.
		/// @return Reference to the graphics context the buffer object is on.
		[[nodiscard]] graphics_context& context() const noexcept;

		/// @brief Returns the starting offset within the vertex buffer allocation.
		/// @return Starting offset within the vertex buffer allocation in bytes.
		[[nodiscard]] usize offset() const noexcept;

		/// @brief Returns the distance between consecutive elements within the buffer.
		/// @return Distance between consecutive elements within the buffer in bytes.
		[[nodiscard]] usize stride() const noexcept;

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

#ifdef TR_ENABLE_CHECKED_GRAPHICS
		/// @brief Returns the vertex attributes of the type associated with the buffer.
		/// @details The returned span may be empty for an untyped buffer.
		/// @return Vertex attributes of the type associated with the buffer.
		[[nodiscard]] std::span<const vertex_attribute> vertex_attributes() const noexcept;
#endif
		/// @endcond

		/// @}
	  private:
		/// @brief Reference to the graphics context the buffer object is on.
		ref<graphics_context> m_context;

		/// @brief Handle to an OpenGL buffer object.
		unsigned int m_buffer;

		/// @brief ID uniquely identifying the buffer.
		internal::graphics_object_id m_id;

		/// @brief Starting offset within the buffer in bytes.
		u32 m_offset;

		/// @brief Distance between consecutive elements within the buffer in bytes.
		u32 m_stride;

#ifdef TR_ENABLE_CHECKED_GRAPHICS
		/// @brief Vertex attributes of the type associated with the buffer. May be empty for an untyped buffer.
		std::span<const vertex_attribute> m_vertex_attributes;
#endif
	};
} // namespace tr

//

/// @ingroup buffer
/// @brief Vertex buffer view formatter.
template <>
struct std::formatter<tr::vertex_buffer_view>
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

	/// @brief Formats a vertex buffer view.
	/// @tparam FormatContext Formatting context type.
	/// @param buffer Vertex buffer view to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(tr::vertex_buffer_view buffer, FormatContext& context) const
	{
		return std::format_to(context.out(), "\"{}\" (ID: {}, VBO: {})", buffer.label(), std::to_underlying(buffer.id()),
							  buffer.gl_buffer());
	}
};