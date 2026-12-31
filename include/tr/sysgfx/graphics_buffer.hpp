/// @file
/// @brief Provides `tr::graphics_buffer`.

#pragma once
#include <tr/sysgfx/basic_graphics_buffer.hpp>
#include <tr/sysgfx/sized_graphics_buffer_view.hpp>
#include <tr/sysgfx/vertex_attribute.hpp>
#include <tr/sysgfx/vertex_buffer_view.hpp>

//

namespace tr
{
	/// @ingroup buffer
	/// @brief Object managing a typed buffer on the graphics device.
	/// @details
	/// Graphics buffers represent a memory allocation on the graphics device. Such allocations are primarily intended for use in graphical
	/// operations and do not model a standard container by default. When that is required, graphics buffers may be mapped to allow CPU-side
	/// access to their content. Empty buffers cannot be mapped, and only one map may be associated with a buffer at any time.
	///
	/// `tr::graphics_buffer` is the typed version of `tr::basic_graphics_buffer`.
	///
	/// Graphics buffers may be empty, i.e. in a state where they are not associated with a graphics device memory allocation. They remain
	/// mostly usable in this state, other than mapping.
	///
	/// `tr::graphics_buffer` objects are associated with a graphics context and are not allowed to outlive their parent context.
	/// @tparam Element Type of the elements of the buffer.
	template <typename Element>
		requires std::is_standard_layout_v<Element>
	class graphics_buffer
	{
	  public:
		/// @name Container traits
		/// @{

		/// @brief Element type used by the buffer.
		using element_type = Element;

		/// @}
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty graphics buffer.
		/// @param context Graphics context to create the buffer on.
		/// @param label Initial label of the buffer.
		[[nodiscard]] explicit graphics_buffer(graphics_context& context, std::string_view label = {}) noexcept
			: m_buffer{context, label}
		{
		}

		/// @brief Graphics buffers are not copyable.
		graphics_buffer(const basic_graphics_buffer&) = delete;

		/// @brief Graphics buffers are not copyable.
		graphics_buffer& operator=(const graphics_buffer&) = delete;

		/// @brief Constructs a graphics buffer by moving the contents of `rhs`.
		/// @param rhs Graphics buffer to move from.
		/// @invalidation All views, maps, and bindings previously associated with `rhs` remain valid, but are now associated with `*this`.
		/// @post `rhs` is empty after the move.
		[[nodiscard]] graphics_buffer(graphics_buffer&& rhs) noexcept = default;

		/// @brief Replaces the graphics buffer with one moved from `rhs`.
		/// @param rhs Graphics buffer to move from.
		/// @pre `*this` must not be mapped.
		/// @invalidation
		/// All views and bindings previously associated with `*this` are invalidated.
		///
		/// All views, maps, and bindings previously associated with `rhs` remain valid, but are now associated with `*this`.
		/// @post `rhs` is empty after the move.
		/// @return Reference to `*this`.
		graphics_buffer& operator=(graphics_buffer&& rhs) noexcept = default;

		/// @brief Destroys the graphics buffer.
		/// @pre The buffer must not be mapped.
		~graphics_buffer() noexcept = default;

		/// @}
		/// @name Element access
		/// @{

		/// @brief Returns a view to the buffer.
		/// @return View to the buffer.
		[[nodiscard]] operator graphics_buffer_view() const noexcept
		{
			return graphics_buffer_view{m_buffer};
		}

		/// @brief Returns a sized view to the buffer.
		/// @return Sized view to the buffer.
		[[nodiscard]] operator sized_graphics_buffer_view() const noexcept
		{
			return sized_graphics_buffer_view{m_buffer};
		}

		/// @brief Returns a vertex buffer view to the buffer.
		/// @return Vertex buffer view to the buffer.
		[[nodiscard]] operator vertex_buffer_view() const noexcept
		{
			return m_buffer.vertex_buffer_view(0, sizeof(element_type), tr::as_vertex_attribute_list<element_type>);
		}

		/// @brief Returns a vertex buffer view to the buffer.
		/// @param offset Starting offset within the buffer.
		/// @pre `offset` must be within the bounds of the buffer.
		/// @return Vertex buffer view to the buffer.
		[[nodiscard]] vertex_buffer_view vertex_buffer_view(usize offset) const noexcept
		{
			return m_buffer.vertex_buffer_view(offset * sizeof(element_type), sizeof(element_type),
											   tr::as_vertex_attribute_list<element_type>);
		}

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Allocates a new storage for the buffer.
		/// @param size Size of the buffer.
		/// @param attributes Attributes of the buffer storage.
		/// @pre The buffer must not be mapped.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void allocate(usize size, graphics_buffer_storage_attribute attributes)
		{
			m_buffer.allocate(size * sizeof(element_type), attributes);
		}

		/// @brief Allocates a new storage for the buffer and uploads initial data into it.
		/// @param data Data to upload into the buffer.
		/// @param attributes Attributes of the buffer storage.
		/// @pre The buffer must not be mapped.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void upload(std::span<const element_type> data, graphics_buffer_storage_attribute attributes)
		{
			m_buffer.upload(std::as_bytes(data), attributes);
		}

		/// @brief Invalidates the data of the buffer when it is no longer needed.
		/// @details This may allow the graphics driver to optimize for performance by allocating a fresh block of memory for the buffer.
		/// This does not invalidate any views or bindings.
		/// @pre The buffer must not be mapped.
		void invalidate() noexcept
		{
			m_buffer.invalidate();
		}

		/// @brief Uploads data to a region of the buffer.
		/// @param offset Starting offset within the buffer.
		/// @param data Data to upload into the buffer.
		/// @pre
		/// The entire region from `offset` to `offset + %data.size()` must be within the bounds of the buffer.
		///
		/// The buffer must not be mapped.
		void upload_region(usize offset, std::span<const element_type> data) noexcept
		{
			m_buffer.upload_region(offset * sizeof(element_type), std::as_bytes(data));
		}

		/// @brief Maps the buffer to CPU memory.
		/// @param attributes Attributes of the map.
		/// @pre
		/// The buffer must not be empty.
		///
		/// The buffer must not already be mapped.
		///
		/// `attributes` must be compatible with the storage attributes of the buffer.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Map of the buffer in CPU memory.
		[[nodiscard]] graphics_buffer_map<element_type> map(graphics_buffer_map_attribute attributes)
		{
			return graphics_buffer_map<element_type>{m_buffer.map(attributes)};
		}

		/// @brief Maps a region of the buffer to CPU memory.
		/// @param offset Offset to the beginning of the mapped region.
		/// @param attributes Attributes of the map.
		/// @param size Size of the mapped region.
		/// @pre
		/// The buffer must not be empty.
		///
		/// `%size` must be greater than 0 and the entire region from `offset` to `offset + %size` must be within the bounds of the buffer.
		///
		/// The buffer must not already be mapped.
		///
		/// `attributes` must be compatible with the storage attributes of the buffer.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Map of a region of the buffer in CPU memory.
		[[nodiscard]] graphics_buffer_map<element_type> map_region(usize offset, usize size, graphics_buffer_map_attribute attributes)
		{
			return graphics_buffer_map<element_type>{
				m_buffer.map_region(offset * sizeof(element_type), size * sizeof(element_type), attributes),
			};
		}

		/// @brief Sets the label of the buffer.
		/// @param label Label of the buffer.
		void set_label(std::string_view label) noexcept
		{
			m_buffer.set_label(label);
		}

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a reference to the graphics context the buffer is on.
		/// @return Reference to the graphics context the buffer is on.
		[[nodiscard]] graphics_context& context() const noexcept
		{
			return m_buffer.context();
		}

		/// @brief Checks whether the buffer is empty.
		/// @return `true` if the buffer is empty, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept
		{
			return m_buffer.empty();
		}

		/// @brief Returns the number of elements in the buffer.
		/// @return Number of elements in the buffer.
		[[nodiscard]] usize size() const noexcept
		{
			return m_buffer.size() / sizeof(element_type);
		}

		/// @brief Checks whether the buffer is mapped.
		/// @return `true` if the buffer is mapped, `false` otherwise.
		[[nodiscard]] bool mapped() const noexcept
		{
			return m_buffer.mapped();
		}

		/// @brief Returns the label of the buffer.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Label of the buffer, or "<unnamed>".
		[[nodiscard]] std::string label() const
		{
			return m_buffer.label();
		}

		/// @}

	  private:
		/// @brief Underlying graphics buffer.
		basic_graphics_buffer m_buffer;
	};
} // namespace tr

//

/// @ingroup buffer
/// @brief Graphics buffer formatter.
template <typename Element>
struct std::formatter<tr::graphics_buffer<Element>>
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

	/// @brief Formats a graphics buffer.
	/// @tparam FormatContext Formatting context type.
	/// @param buffer Graphics buffer to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(const tr::graphics_buffer<Element>& buffer, FormatContext& context) const
	{
		return std::format_to(context.out(), "{}", tr::graphics_buffer_view{buffer});
	}
};