/// @file
/// @brief Provides `tr::mapped_untyped_graphics_buffer_span`.

#pragma once
#include <tr/sysgfx/internal/gl_buffer_object_unmapper.hpp>
#include <tr/utility/enum.hpp>
#include <tr/utility/pointer_iterator.hpp>
#include <tr/utility/ref.hpp>
#include <tr/utility/unique_handle.hpp>

namespace tr
{
	class graphics_context;
}

//

namespace tr
{
	/// @ingroup buffer
	/// @brief Graphics buffer map attribute.
	/// @details Multiple graphics buffer map attributes may be ORed together.
	enum class graphics_buffer_map_attribute : unsigned int
	{
		/// @brief Whether reading through the map should be allowed.
		/// @hideinitializer
		readable = 1,

		/// @brief Whether writing through the map should be allowed.
		/// @hideinitializer
		writable = 2,
	};

	/// @cond implementation_details
	TR_DEFINE_ENUM_BITMASK_OPERATORS(graphics_buffer_map_attribute);
	/// @endcond

	//

	/// @ingroup buffer
	/// @brief Object representing a graphics buffer map.
	/// @details
	/// Graphics buffers may be mapped to CPU memory for the purposes or reading or writing. `tr::graphics_buffer_map` objects manage maps
	/// of graphics buffers and are an extension of the `std::span` interface. No two `tr::graphics_buffer_map` objects may represent the
	/// same graphics buffer map.
	///
	/// `tr::graphics_buffer_map` objects may be empty, i.e. in a state where they do not represent an actual buffer map. They remain fully
	/// usable in this state, though some operations are meaningless for such objects.
	///
	/// `tr::graphics_buffer_map` objects are associated with a graphics context and a graphics buffer and are not allowed to outlive
	/// either.
	/// @tparam Element Element type of the map.
	template <typename Element>
		requires std::is_standard_layout_v<Element>
	class graphics_buffer_map
	{
	  public:
		/// @name Container traits
		/// @{

		/// @brief Element type used by the map.
		using element_type = Element;

		/// @brief Value type used by the map.
		using value_type = element_type;

		/// @brief Pointer type used by the map.
		using pointer = element_type*;

		/// @brief Constant pointer type used by the map.
		using const_pointer = const element_type*;

		/// @brief Reference type used by the map.
		using reference = element_type&;

		/// @brief Constant reference type used by the map.
		using const_reference = const element_type&;

		/// @brief Size type used by the map.
		using size_type = std::span<element_type>::size_type;

		/// @brief Difference type used by the map.
		using difference_type = std::span<element_type>::difference_type;

		/// @brief Constant iterator type used by the map.
		class const_iterator : public pointer_iterator<const_iterator, const_pointer>
		{
		  public:
			/// @name Constructors, destructors, and assignment operators
			/// @{

			using pointer_iterator<const_iterator, const_pointer>::pointer_iterator;

			/// @}
		};

		/// @brief Iterator type used by the map.
		class iterator : public pointer_iterator<iterator, pointer>
		{
		  public:
			/// @name Constructors, destructors, and assignment operators
			/// @{

			using pointer_iterator<iterator, pointer>::pointer_iterator;

			/// @}
			/// @name Observers
			/// @{

			/// @brief Converts the iterator into a constant iterator.
			/// @return Equivalent constant iterator.
			[[nodiscard]] operator const_iterator() const noexcept
			{
				return const_iterator{this->base()};
			}

			/// @}
		};

		/// @}
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @cond gl_interop
		/// @brief Constructs a graphics buffer map.
		/// @param context Reference to the graphics context the mapped graphics buffer is on.
		/// @param buffer Handle to an OpenGL buffer object.
		/// @param span Span to the mapped buffer.
		[[nodiscard]] graphics_buffer_map(graphics_context& context, unsigned int buffer, std::span<element_type> span) noexcept
			: m_map{buffer, internal::gl_buffer_object_unmapper{context}}
			, m_span{span}
		{
		}

		/// @brief Constructs a graphics buffer map from an untyped graphics buffer map.
		/// @param untyped Untyped graphics buffer map to convert.
		[[nodiscard]] explicit graphics_buffer_map(graphics_buffer_map<std::byte>&& untyped) noexcept
			requires(!std::same_as<element_type, std::byte>)
			: m_map{std::move(untyped.m_map)}
			, m_span{reinterpret_span<element_type>(untyped.m_span)}
		{
			untyped.m_span = {};
		}
		/// @endcond

		/// @brief Graphics buffer maps are not copyable.
		graphics_buffer_map(const graphics_buffer_map&) = delete;

		/// @brief Graphics buffer maps are not copyable.
		graphics_buffer_map& operator=(const graphics_buffer_map&) = delete;

		/// @brief Constructs a graphics buffer span by transferring ownership from another `tr::graphics_buffer_map`.
		/// @param rhs Graphics buffer map to move from.
		/// @invalidation All spans and references to elements of the map previously associated with `rhs` remain valid, but are now
		/// associated with the equivalent map in `*this`.
		/// @post `rhs` is left empty after the move.
		[[nodiscard]] graphics_buffer_map(graphics_buffer_map&& rhs) noexcept
			: m_map{std::move(rhs.m_map)}
			, m_span{std::exchange(rhs.m_span, std::span<element_type>{})}
		{
		}

		/// @brief Destroys the currently held graphics buffer map and replaces it with one moved from another `tr::graphics_buffer_map`.
		/// @param rhs Graphics buffer map to move from.
		/// @invalidation
		/// All spans and references to elements of the map previously associated with `*this` are invalidated.
		///
		/// All spans and references to elements of the map previously associated with `rhs` remain valid, but are now associated with the
		/// equivalent map in `*this`.
		/// @post `rhs` is left empty after the move.
		/// @return Reference to `*this`.
		graphics_buffer_map& operator=(graphics_buffer_map&& rhs) noexcept
		{
			m_map = std::move(rhs.m_map);
			m_span = std::exchange(rhs.m_span, std::span<element_type>{});
			return *this;
		}

		/// @}
		/// @name Iterators
		/// @{

		/// @brief Returns an iterator to the beginning of the map.
		/// @return Iterator to the beginning of the map.
		[[nodiscard]] iterator begin() const noexcept
		{
			return iterator{m_span.data()};
		}

		/// @brief Returns a const-qualified iterator to the beginning of the map.
		/// @return Iterator to the beginning of the map.
		[[nodiscard]] const_iterator cbegin() const noexcept
		{
			return const_iterator{m_span.data()};
		}

		/// @brief Returns an iterator to the end of the map.
		/// @return Iterator to the end of the map.
		[[nodiscard]] iterator end() const noexcept
		{
			return iterator{m_span.data() + m_span.size()};
		}

		/// @brief Returns a const-qualified iterator to the end of the map.
		/// @return Iterator to the end of the map.
		[[nodiscard]] const_iterator cend() const noexcept
		{
			return const_iterator{m_span.data() + m_span.size()};
		}

		/// @}
		/// @name Element access
		/// @{

		/// @brief Returns a reference to the first element of the map.
		/// @pre The map must not be empty.
		/// @return Reference to the first element of the map.
		[[nodiscard]] reference front() const noexcept
		{
			TR_ASSERT(!empty(), "Tried to get front element of an empty graphics buffer map.");

			return m_span.front();
		}

		/// @brief Returns a reference to the last element of the map.
		/// @pre The map must not be empty.
		/// @return Reference to the last element of the map.
		[[nodiscard]] reference back() const noexcept
		{
			TR_ASSERT(!empty(), "Tried to get back element of an empty graphics buffer map.");

			return m_span.back();
		}

		/// @brief Returns a reference to an element of the map.
		/// @pre `offset` must be less than the size of the map.
		/// @return Reference to an element of the map.
		[[nodiscard]] reference at(size_type offset) const noexcept
		{
			TR_ASSERT(offset < size(), "Tried to get out-of-bounds element at index {} of a graphics buffer map of size {}.", offset,
					  size());

			return m_span[offset];
		}

		/// @brief Returns a reference to an element of the map.
		/// @pre `offset` must be less than the size of the map.
		/// @return Reference to an element of the map.
		[[nodiscard]] reference operator[](size_type offset) const noexcept
		{
			TR_ASSERT(offset < size(), "Tried to get out-of-bounds element at index {} of a graphics buffer map of size {}.", offset,
					  size());

			return m_span[offset];
		}

		/// @brief Returns a pointer to the beginning of the map.
		/// @return Pointer to the beginning of the map.
		[[nodiscard]] pointer data() const noexcept
		{
			return m_span.data();
		}

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the number of elements in the map.
		/// @return Number of elements in the map.
		[[nodiscard]] size_type size() const noexcept
		{
			return m_span.size();
		}

		/// @brief Returns the size of the map in bytes.
		/// @return Size of the map in bytes.
		[[nodiscard]] size_type size_bytes() const noexcept
		{
			return m_span.size_bytes();
		}

		/// @brief Checks whether the map is empty.
		/// @return `true` if the map is empty, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept
		{
			return m_span.empty();
		}

		/// @brief Returns a reference to the graphics context the graphics buffer map is on.
		/// @pre The map must not be empty.
		/// @return Reference to the graphics context the graphics buffer map is on.
		[[nodiscard]] graphics_context& context() const noexcept
		{
			TR_ASSERT(!empty(), "Tried to get the context of an empty graphics buffer map.");

			return m_map.get_deleter().context;
		}

		/// @}
		/// @name Subviews
		/// @{

		/// @brief Returns a span to the map.
		/// @return Span to the map.
		[[nodiscard]] std::span<element_type> span() const noexcept
		{
			return m_span;
		}

		/// @brief Returns a subspan to the first `Count` elements of the map.
		/// @tparam Count Number of elements in the subspan.
		/// @pre `Count` must be less than or equal to the size of the map.
		/// @return Subspan to the first `Count` elements of the map.
		template <size_type Count>
		[[nodiscard]] std::span<element_type, Count> first() const noexcept
		{
			return m_span.template first<Count>();
		}

		/// @brief Returns a subspan to the first `count` elements of the map.
		/// @param count Number of elements in the subspan.
		/// @pre `count` must be less than or equal to the size of the map.
		/// @return Subspan to the first `count` elements of the map.
		[[nodiscard]] std::span<element_type> first(size_type count) const noexcept
		{
			TR_ASSERT(count <= size(), "Tried to get a span of the first {} element in a graphics buffer map of size {}.", count, size());

			return m_span.first(count);
		}

		/// @brief Returns a subspan to the last `Count` elements of the map.
		/// @tparam Count Number of elements in the subspan.
		/// @pre `Count` must be less than or equal to the size of the map.
		/// @return Subspan to the last `Count` elements of the map.
		template <size_type Count>
		[[nodiscard]] std::span<element_type, Count> last() const noexcept
		{
			return m_span.template last<Count>();
		}

		/// @brief Returns a subspan to the last `count` elements of the map.
		/// @param count Number of elements in the subspan.
		/// @pre `count` must be less than or equal to the size of the map.
		/// @return Subspan to the last `count` elements of the map.
		[[nodiscard]] std::span<element_type> last(size_type count) const noexcept
		{
			TR_ASSERT(count <= size(), "Tried to get a span of the last {} element in a graphics buffer map of size {}.", count, size());

			return m_span.last(count);
		}

		/// @brief Returns a subspan of the map.
		/// @tparam Offset Starting offset of the subspan.
		/// @tparam Count Number of elements in the subspan, or `std::dynamic_extent`.
		/// @pre The beginning and end of the subspan must be within the bounds of the map.
		/// @return Subspan of the map.
		template <size_type Offset, size_type Count = std::dynamic_extent>
		[[nodiscard]] auto subspan() const noexcept
		{
			return m_span.template subspan<Offset, Count>();
		}

		/// @brief Returns a subspan of the map.
		/// @param offset Starting offset of the subspan.
		/// @param count Number of elements in the subspan, or `std::dynamic_extent`.
		/// @pre The beginning and end of the subspan must be within the bounds of the map.
		/// @return Subspan of the map.
		[[nodiscard]] std::span<element_type> subspan(size_type offset, size_type count = std::dynamic_extent) const noexcept
		{
			return m_span.subspan(offset, count);
		}

		/// @}

	  private:
		/// @brief Managed handle to an OpenGL buffer object map.
		unique_handle<unsigned int, 0, internal::gl_buffer_object_unmapper> m_map;

		/// @brief Buffer object map span.
		std::span<element_type> m_span;
	};
} // namespace tr