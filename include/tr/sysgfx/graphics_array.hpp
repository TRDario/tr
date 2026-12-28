/// @file
/// @brief Provides `tr::graphics_array`.

#pragma once
#include <tr/sysgfx/graphics_buffer.hpp>

//

namespace tr
{
	/// @ingroup buffer
	/// @brief Object representing a fixed-size graphics array.
	/// @details
	/// `tr::graphics_array` is a specialization of `tr::graphics_buffer` that is optimized for static, immutable allocations. The object
	/// itself, however, may still reallocate the data at any time. Graphics array cannot be mapped.
	///
	/// Graphics arrays may be empty, i.e. in a state where they are not associated with a graphics device memory allocation. They remain
	/// mostly usable in this state, other than mapping.
	///
	/// `tr::graphics_array` objects are associated with a graphics context and are not allowed to outlive their parent context.
	/// @tparam Element Type of the elements of the array.
	template <typename Element>
		requires std::is_standard_layout_v<Element>
	class graphics_array
	{
	  public:
		/// @name Container traits
		/// @{

		/// @brief Element type used by the array.
		using element_type = Element;

		/// @}
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty graphics array.
		/// @param context Graphics context to create the array on.
		/// @param label Initial label of the array.
		[[nodiscard]] explicit graphics_array(graphics_context& context, std::string_view label = {}) noexcept
			: m_buffer{context, label}
		{
		}

		/// @brief Constructs a graphics array.
		/// @param context Graphics context to create the array on.
		/// @param data Initial data of the array.
		/// @param label Initial label of the array.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] graphics_array(graphics_context& context, std::span<const element_type> data, std::string_view label = {})
			: m_buffer{context, label}
		{
			upload(data);
		}

		/// @brief Graphics arrays are not copyable.
		graphics_array(const graphics_array&) = delete;

		/// @brief Graphics arrays are not copyable.
		graphics_array& operator=(const graphics_array&) = delete;

		/// @brief Constructs a graphics array by moving the contents of `rhs`.
		/// @param rhs Graphics array to move from.
		/// @invalidation All views, maps, and bindings previously associated with `rhs` remain valid, but are now associated with `*this`.
		/// @post `rhs` is empty after the move.
		[[nodiscard]] graphics_array(graphics_array&& rhs) noexcept = default;

		/// @brief Replaces the graphics array with one moved from `rhs`.
		/// @param rhs Graphics array to move from.
		/// @invalidation
		/// All views and bindings previously associated with `*this` are invalidated.
		///
		/// All views, maps, and bindings previously associated with `rhs` remain valid, but are now associated with `*this`.
		/// @post `rhs` is empty after the move.
		/// @return Reference to `*this`.
		graphics_array& operator=(graphics_array&& rhs) noexcept = default;

		/// @}
		/// @name Element access
		/// @{

		/// @brief Returns a view to the array.
		/// @return View to the array.
		[[nodiscard]] operator graphics_buffer_view() const noexcept
		{
			return graphics_buffer_view{m_buffer};
		}

		/// @brief Returns a sized view to the array.
		/// @return Sized view to the array.
		[[nodiscard]] operator sized_graphics_buffer_view() const noexcept
		{
			return sized_graphics_buffer_view{m_buffer};
		}

		/// @brief Returns a vertex buffer view to the array.
		/// @return Vertex buffer view to the array.
		[[nodiscard]] operator vertex_buffer_view() const noexcept
		{
			return tr::vertex_buffer_view{m_buffer};
		}

		/// @brief Returns a vertex buffer view to the array.
		/// @param offset Starting offset within the array.
		/// @pre `offset` must be within the bounds of the array.
		/// @return Vertex buffer view to the array.
		[[nodiscard]] vertex_buffer_view vertex_buffer_view(usize offset) const noexcept
		{
			return m_buffer.vertex_buffer_view(offset);
		}

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Replaces the data of the array.
		/// @param data Data to replace the array with.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void upload(std::span<const element_type> data)
		{
			m_buffer.upload(data, graphics_buffer_storage_attribute::none);
		}

		/// @brief Sets the label of the array.
		/// @param label Label of the array.
		void set_label(std::string_view label) noexcept
		{
			m_buffer.set_label(label);
		}

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a reference to the graphics context the array is on.
		/// @return Reference to the graphics context the array is on.
		[[nodiscard]] graphics_context& context() const noexcept
		{
			return m_buffer.context();
		}

		/// @brief Checks whether the array is empty.
		/// @return `true` if the array is empty, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept
		{
			return m_buffer.empty();
		}

		/// @brief Returns the number of elements in the array.
		/// @return Number of elements in the array.
		[[nodiscard]] usize size() const noexcept
		{
			return m_buffer.size();
		}

		/// @brief Returns the label of the array.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Label of the array, or "<unnamed>".
		[[nodiscard]] std::string label() const
		{
			return m_buffer.label();
		}

		/// @}

	  private:
		/// @brief Underlying graphics buffer.
		graphics_buffer<element_type> m_buffer;
	};
} // namespace tr

//

/// @ingroup buffer
/// @brief Graphics array formatter.
template <typename Element>
struct std::formatter<tr::graphics_array<Element>>
{
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() != context.end() && *context.begin() != '}') {
			throw std::format_error{"Invalid graphics array format specification."};
		}
		return context.begin();
	}

	/// @brief Formats a graphics array.
	/// @tparam FormatContext Formatting context type.
	/// @param array Graphics array to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(const tr::graphics_array<Element>& array, FormatContext& context) const
	{
		return std::format_to(context.out(), "{}", tr::graphics_buffer_view{array});
	}
};