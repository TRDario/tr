/// @file
/// @brief Provides `tr::vertex_array` and related functionality.

#pragma once
#include <tr/sysgfx/internal/graphics_object_id.hpp>
#include <tr/sysgfx/vertex_binding.hpp>
#include <tr/utility/opt_ref.hpp>
#include <tr/utility/unique_handle.hpp>

namespace tr
{
	class graphics_buffer_view;
	class graphics_context;
	class vertex_buffer_view;
} // namespace tr

//

namespace tr
{
	/// @ingroup vertex_array
	/// @brief Object representing a vertex array object.
	/// @details
	/// A vertex array object is a graphical object that stores all of the state needed to supply vertex data. It stores the format of the
	/// vertex data as well as the vertex and index buffer objects providing the vertex data arrays. Note that a vertex array merely
	/// references the buffers, it does not copy or freeze their contents; if referenced buffers are modified later, those changes will be
	/// seen when using the vertex array.
	///
	/// `tr::vertex_array` objects manage vertex array objects. No two `tr::vertex_array` objects may represent the same vertex array.
	///
	/// `tr::vertex_array` objects may be 'empty', i.e. in a state where they do not actually represent any vertex arrays. Most operations
	/// are not allowed on empty `tr::vertex_array` objects.
	///
	/// Non-empty `tr::vertex_array` objects are associated with a graphics context and a span of vertex binding descriptions and are not
	/// allowed to outlive either.
	class vertex_array
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty vertex array.
		[[nodiscard]] vertex_array() noexcept = default;

		/// @brief Constructs a vertex array.
		/// @param context Graphics context to create the vertex array on.
		/// @param bindings Vertex bindings of the vertex array.
		/// @param label Label of the vertex array.
		/// @pre All vertex attributes in `bindings` must be valid.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] vertex_array(graphics_context& context, std::span<const vertex_binding> bindings, std::string_view label = {});

		/// @brief Vertex arrays are not copyable.
		vertex_array(const vertex_array&) = delete;

		/// @brief Vertex arrays are not copyable.
		vertex_array& operator=(const vertex_array&) = delete;

		/// @brief Constructs a vertex array by moving the contents of `rhs`.
		/// @param rhs Vertex array to move from.
		/// @invalidation All bindings previously associated with `rhs` remain valid, but are now associated with `*this`.
		/// @post `rhs` is left empty after the move.
		[[nodiscard]] vertex_array(vertex_array&& rhs) noexcept = default;

		/// @brief Replaces the vertex array with one moved from `rhs`.
		/// @param rhs Vertex array to move from.
		/// @invalidation
		/// All bindings previously associated with `*this` are invalidated.
		///
		/// All bindings previously associated with `rhs` remain valid, but are now associated with `*this`.
		/// @post `rhs` is left empty after the move.
		/// @return Reference to `*this`.
		vertex_array& operator=(vertex_array&& rhs) noexcept = default;

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Sets a vertex buffer on the vertex array.
		/// @param slot Slot to set the buffer in.
		/// @param buffer View to the buffer to set as active.
		/// @pre
		/// The vertex array must not be empty.
		///
		/// `buffer` must be associated with the same context and must be compatible with the vertex format of the vertex array.
		void set_vertex_buffer(usize slot, vertex_buffer_view buffer) noexcept;

		/// @brief Sets the index buffer of the vertex array.
		/// @param buffer View to the buffer to set as active.
		/// @pre
		/// The vertex array must not be empty.
		///
		/// `buffer` must be associated with the same context as the vertex array.
		void set_index_buffer(graphics_buffer_view buffer) noexcept;

		/// @brief Sets the label of the vertex array.
		/// @param label Label of the vertex array.
		/// @pre The vertex array must not be empty.
		void set_label(std::string_view label) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Checks whether the `tr::vertex_array` represents a vertex array.
		/// @return `true` if the `tr::vertex_array` represents a vertex array, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept;

		/// @brief Returns a reference to the graphics context the vertex array is on.
		/// @pre The vertex array must not be empty.
		/// @return Reference to the graphics context the vertex array is on.
		[[nodiscard]] graphics_context& context() const noexcept;

		/// @brief Returns the label of the vertex array.
		/// @pre The vertex array must not be empty.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Label of the vertex array.
		[[nodiscard]] std::string label() const;

		/// @cond gl_interop
		/// @brief Returns a handle to the underlying OpenGL vertex array object.
		/// @return Handle to the underlying OpenGL vertex array object.
		[[nodiscard]] unsigned int gl_vertex_array() const noexcept;
		/// @endcond

		/// @cond implementation_details
		/// @brief Returns the ID uniquely identifying the vertex array.
		/// @return ID uniquely identifying the vertex array.
		[[nodiscard]] internal::graphics_object_id id() const noexcept;
		/// @endcond

		/// @}

	  private:
		/// @brief OpenGL vertex array object deleter.
		struct gl_vertex_array_object_deleter
		{
			/// @brief Reference to the graphics context the vertex array object is on.
			opt_ref<graphics_context> context;

			/// @brief ID uniquely identifying the vertex array.
			unique_handle<internal::graphics_object_id, internal::graphics_object_id::invalid> id;

			/// @name Constructors, destructors, and assignment operators
			/// @{

			/// @brief Constructs an empty OpenGL vertex array object deleter.
			[[nodiscard]] gl_vertex_array_object_deleter() noexcept = default;

			/// @brief Constructs a OpenGL vertex array object deleter.
			[[nodiscard]] gl_vertex_array_object_deleter(graphics_context& context) noexcept;

			/// @}
			/// @name Operations
			/// @{

			/// @brief Destroys the vertex array object.
			/// @param handle OpenGL vertex array object handle.
			void operator()(unsigned int handle) const noexcept;

			/// @}
		};

		/// @brief Vertex array slot.
		struct slot
		{
#ifdef TR_ENABLE_CHECKED_GRAPHICS
			/// @brief Vertex binding associated with the slot.
			vertex_binding binding;
#endif

			/// @brief ID of the vertex buffer set on the slot.
			internal::graphics_object_id buffer_id{internal::graphics_object_id::invalid};

			/// @brief Starting offset within the buffer set on the slot.
			usize buffer_offset{};

			/// @brief Stride between the elements of the vertex buffer set on the slot.
			usize buffer_stride{};
		};

		//

		/// @brief Managed handle to an OpenGL vertex array object.
		unique_handle<unsigned int, 0, gl_vertex_array_object_deleter> m_vertex_array;

		/// @brief Slots of the vertex array.
		std::vector<slot> m_slots;

		/// @brief ID of the set index buffer.
		internal::graphics_object_id m_index_buffer_id;
	};
} // namespace tr

//

/// @ingroup vertex_array
/// @brief Vertex array formatter.
template <>
struct std::formatter<tr::vertex_array>
{
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() != context.end() && *context.begin() != '}') {
			throw std::format_error{"Invalid vertex array format specification."};
		}
		return context.begin();
	}

	/// @brief Formats a vertex array.
	/// @tparam FormatContext Formatting context type.
	/// @param array Vertex array to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(const tr::vertex_array& array, FormatContext& context) const
	{
		if (!array.empty()) {
			return std::format_to(context.out(), "\"{}\" (ID: {}, VAO: {})", array.label(), std::to_underlying(array.id()),
								  array.gl_vertex_array());
		}
		else {
			return std::format_to(context.out(), "<empty vertex array at {}>", static_cast<const void*>(&array));
		}
	}
};