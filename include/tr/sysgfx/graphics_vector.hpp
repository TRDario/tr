/// @file
/// @brief Provides `tr::graphics_vector`.

#pragma once
#include <tr/sysgfx/graphics_buffer.hpp>

//

namespace tr
{
	/// @ingroup buffer
	/// @brief Object representing a graphics buffer with `std::vector`-like growth and reallocation semantics.
	/// @details
	/// `tr::graphics_vector` is a specialization of `tr::graphics_buffer` that is optimized for variable-size, dynamic buffers that change
	/// often. Their memory model is loosely based on that of `std::vector`: buffers have both a size and capacity, and are only reallocated
	/// when their capacity is exceeded.
	///
	/// `tr::graphics_vector` objects are associated with a graphics context and are not allowed to outlive their parent context.
	/// @tparam Element Type of the elements of the vector.
	template <typename Element>
		requires std::is_standard_layout_v<Element>
	class graphics_vector
	{
	  public:
		/// @name Container traits
		/// @{

		/// @brief Element type used by the vector.
		using element_type = Element;

		/// @}
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty graphics vector.
		/// @param context Graphics context to create the vector on.
		/// @param label Initial label of the vector.
		[[nodiscard]] explicit graphics_vector(graphics_context& context, std::string_view label = {}) noexcept
			: m_buffer{context, label}
		{
		}

		/// @brief Graphics vectors are not copyable.
		graphics_vector(const graphics_vector&) = delete;

		/// @brief Graphics vectors are not copyable.
		graphics_vector& operator=(const graphics_vector&) = delete;

		/// @brief Constructs a graphics vector by moving the contents of `rhs`.
		/// @param rhs Graphics vector to move from.
		/// @invalidation All views, maps, and bindings previously associated with `rhs` remain valid, but are now associated with `*this`.
		/// @post `rhs` is empty after the move.
		[[nodiscard]] graphics_vector(graphics_vector&& rhs) noexcept = default;

		/// @brief Replaces the graphics vector with one moved from `rhs`.
		/// @param rhs Graphics vector to move from.
		/// @pre `*this` must not be mapped.
		/// @invalidation
		/// All views and bindings previously associated with `*this` are invalidated.
		///
		/// All views, maps, and bindings previously associated with `rhs` remain valid, but are now associated with `*this`.
		/// @post `rhs` is empty after the move.
		/// @return Reference to `*this`.
		graphics_vector& operator=(graphics_vector&& rhs) noexcept = default;

		/// @brief Destroys the graphics vector.
		/// @pre The vector must not be mapped.
		~graphics_vector() noexcept = default;

		/// @}
		/// @name Element access
		/// @{

		/// @brief Returns a view to the vector.
		/// @return View to the vector.
		[[nodiscard]] operator graphics_buffer_view() const noexcept
		{
			return graphics_buffer_view{m_buffer};
		}

		/// @brief Returns a sized view to the vector.
		/// @return Sized view to the vector.
		[[nodiscard]] operator sized_graphics_buffer_view() const noexcept
		{
			return sized_graphics_buffer_view{m_buffer};
		}

		/// @brief Returns a vertex buffer view to the vector.
		/// @return Vertex buffer view to the vector.
		[[nodiscard]] operator vertex_buffer_view() const noexcept
		{
			return tr::vertex_buffer_view{m_buffer};
		}

		/// @brief Returns a vertex buffer view to the vector.
		/// @param offset Starting offset within the vector.
		/// @pre `offset` must be within the bounds of the vector.
		/// @return Vertex buffer view to the vector.
		[[nodiscard]] vertex_buffer_view vertex_buffer_view(usize offset) const noexcept
		{
			TR_ASSERT(offset < m_size,
					  "Tried to create a vertex buffer view with a starting offset of {} in graphics vector {} of size {}.", offset, *this,
					  m_size);

			return m_buffer.vertex_buffer_view(offset);
		}

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Erases all elements from the vector.
		/// @pre The vector must not be mapped.
		/// @invalidation All views and bindings previously associated with `*this` are invalidated.
		void clear() noexcept
		{
			m_buffer.invalidate();
			m_size = 0;
		}

		/// @brief Clears the vector and reserves a certain capacity for it, potentially reallocating it in the process.
		/// @param capacity New capacity of the vector.
		/// @pre The vector must not be mapped.
		/// @invalidation If the new capacity exceeds the current capacity of the vector, all views and bindings previously associated with
		/// `*this` are invalidated.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void reserve(usize capacity)
		{
			TR_ASSERT(!mapped(), "Tried to reserve mapped graphics vector {}.", *this);

			if (capacity > m_buffer.size()) {
				m_buffer.allocate(std::bit_ceil(capacity),
								  graphics_buffer_storage_attribute::dynamic | graphics_buffer_storage_attribute::writable_map);
				m_size = 0;
			}
			else {
				m_buffer.invalidate();
			}
		}

		/// @brief Clears the vector and reserves a certain size for it, potentially reallocating it in the process.
		/// @param size New size of the vector.
		/// @pre The vector must not be mapped.
		/// @invalidation If the new size exceeds the current capacity of the vector, all views and bindings previously associated with
		/// `*this` are invalidated.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void resize(usize size)
		{
			TR_ASSERT(!mapped(), "Tried to resize mapped graphics vector {}.", *this);

			reserve(size);
			m_size = size;
		}

		/// @brief Sets the contents of the vector, potentially reallocating it in the process.
		/// @param data Data to copy into the vector.
		/// @pre The vector must not be mapped.
		/// @invalidation If the size of `data` exceeds the current capacity of the vector, all views and bindings previously associated
		/// with `*this` are invalidated.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set(std::span<const element_type> data)
		{
			TR_ASSERT(!mapped(), "Tried to set mapped graphics vector {}.", *this);

			resize(data.size());
			set_region(0, data);
		}

		/// @brief Sets a region of the vector.
		/// @param offset Starting offset within the vector.
		/// @param data Data to copy into the vector.
		/// @pre
		/// The entire region from `offset` to `offset + %data.size()` must be within the bounds of the vector.
		///
		/// The vector must not be mapped.
		void set_region(usize offset, std::span<const element_type> data) noexcept
		{
			TR_ASSERT(!mapped(), "Tried to set a region of mapped graphics vector {}.", *this);
			TR_ASSERT(offset + data.size() <= m_size, "Tried to upload to region from {} to {} in graphics vector {} of size {}.", offset,
					  offset + data.size(), *this, m_size);

			m_buffer.upload_region(offset, data);
		}

		/// @brief Maps the vector to CPU memory.
		/// @details Graphics vector maps are write-only.
		/// @pre
		/// The vector must not be empty.
		///
		/// The vector must not already be mapped.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Map of the vector in CPU memory.
		[[nodiscard]] graphics_buffer_map<element_type> map()
		{
			TR_ASSERT(!empty(), "Tried to map empty graphics vector {}.", *this);
			TR_ASSERT(!mapped(), "Tried to map already mapped graphics vector {}.", *this);

			return m_buffer.map_region(0, m_size, graphics_buffer_map_attribute::writable);
		}

		/// @brief Maps a region of the vector to CPU memory.
		/// @details Graphics vector maps are write-only.
		/// @param offset Offset to the beginning of the mapped region.
		/// @param size Size of the mapped region.
		/// @pre
		/// The vector must not be empty.
		///
		/// `%size` must be greater than 0 and the entire region from `offset` to `offset + %size` must be within the bounds of the vector.
		///
		/// The vector must not already be mapped.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Map of a region of the vector in CPU memory.
		[[nodiscard]] graphics_buffer_map<element_type> map_region(usize offset, usize size)
		{
			TR_ASSERT(!empty(), "Tried to map empty graphics vector {}.", *this);
			TR_ASSERT(!mapped(), "Tried to map already mapped graphics vector {}.", *this);
			TR_ASSERT(offset + size <= m_size, "Tried to map region from {} to {} in graphics vector {} of size {}.", offset, offset + size,
					  *this, m_size);

			return m_buffer.map_region(offset, size, graphics_buffer_map_attribute::writable);
		}

		/// @brief Sets the label of the vector.
		/// @param label Label of the vector.
		void set_label(std::string_view label) noexcept
		{
			m_buffer.set_label(label);
		}

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a reference to the graphics context the vector is on.
		/// @return Reference to the graphics context the vector is on.
		[[nodiscard]] graphics_context& context() const noexcept
		{
			return m_buffer.context();
		}

		/// @brief Checks whether the vector is empty.
		/// @return `true` if the vector is empty, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept
		{
			return m_size == 0;
		}

		/// @brief Returns the number of elements in the vector.
		/// @return Number of elements in the vector.
		[[nodiscard]] usize size() const noexcept
		{
			return m_size;
		}

		/// @brief Returns the number of elements that may be stored in the vector without requiring reallocation.
		/// @return Number of elements that may be stored in the vector without requiring reallocation.
		[[nodiscard]] usize capacity() const noexcept
		{
			return m_buffer.size();
		}

		/// @brief Checks whether the vector is mapped.
		/// @return `true` if the vector is mapped, `false` otherwise.
		[[nodiscard]] bool mapped() const noexcept
		{
			return m_buffer.mapped();
		}

		/// @brief Returns the label of the vector.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Label of the vector, or "<unnamed>".
		[[nodiscard]] std::string label() const
		{
			return m_buffer.label();
		}

		/// @}

	  private:
		/// @brief Underlying graphics buffer.
		graphics_buffer<element_type> m_buffer;

		/// @brief Size of the buffer in bytes.
		usize m_size;
	};
} // namespace tr

//

/// @brief Graphics vector formatter.
template <typename Element>
struct std::formatter<tr::graphics_vector<Element>>
{
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() != context.end() && *context.begin() != '}') {
			throw std::format_error{"Invalid graphics vector format specification."};
		}
		return context.begin();
	}

	/// @brief Formats a graphics vector.
	/// @tparam FormatContext Formatting context type.
	/// @param vector Graphics vector to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(const tr::graphics_vector<Element>& vector, FormatContext& context) const
	{
		return std::format_to(context.out(), "{}", tr::graphics_buffer_view{vector});
	}
};