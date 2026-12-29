/// @file
/// @brief Provides `tr::basic_zstring_view` and related functionality.

/// @ingroup containers
/// @defgroup zstring_view NUL-terminated string views
/// @brief Contains `tr::basic_zstring_view` and related functionality.

#pragma once
#include <tr/utility/binary_io_specializations.hpp>
#include <tr/utility/pointer_iterator.hpp>

//

namespace tr
{
	/// @ingroup zstring_view
	/// @brief View to a NUL-terminated string.
	/// @tparam CharT Character type used by the string.
	/// @tparam Traits Character traits used by the string.
	template <typename CharT, typename Traits = std::char_traits<CharT>>
	class basic_zstring_view
	{
	  public:
		/// @name Container traits
		/// @{

		/// @brief Character traits used by the string.
		using traits_type = Traits;

		/// @brief Size type used by the string.
		using size_type = usize;

		/// @brief Difference type used by the string.
		using difference_type = ssize;

		/// @brief Character type used by the string.
		using value_type = CharT;

		/// @brief Pointer type used by the string.
		using pointer = CharT*;

		/// @brief Constant pointer type used by the string.
		using const_pointer = const CharT*;

		/// @brief Reference type used by the string.
		using reference = CharT&;

		/// @brief Constant reference type used by the string.
		using const_reference = const CharT&;

		/// @brief End sentinel type used by the string.
		struct end_sentinel
		{
		};

		/// @brief Iterator type used by the string.
		struct iterator : pointer_iterator<iterator, const_pointer>
		{
			using pointer_iterator<iterator, const_pointer>::pointer_iterator;

			/// @brief Checks whether the iterator is pointing to the end of a NUL-terminated string.
			/// @return `true` if the iterator is pointing to the end of the string, `false` otherwise.
			[[nodiscard]] constexpr bool operator==(end_sentinel) const noexcept
			{
				return *this == iterator{} || Traits::eq(**this, CharT{});
			}
		};

		/// @}

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty string view.
		[[nodiscard]] constexpr basic_zstring_view() noexcept = default;

		/// @brief Constructs a string view from a NUL-terminated string pointer.
		/// @param ptr Pointer to a NUL-terminated string.
		[[nodiscard]] constexpr basic_zstring_view(const CharT* ptr) noexcept
			: m_begin{ptr}
		{
		}

		/// @brief Constructs a string view from a standard string.
		/// @tparam Allocator String allocator.
		/// @param string Standard string.
		template <typename Allocator>
		[[nodiscard]] constexpr basic_zstring_view(const std::basic_string<CharT, Traits, Allocator>& string) noexcept
			: m_begin{string.c_str()}
		{
		}

		/// @brief Constructs a string view from an iterator to another string view.
		/// @param it Iterator to the first character in the string view.
		[[nodiscard]] explicit constexpr basic_zstring_view(basic_zstring_view::iterator it) noexcept
			: m_begin{it.base()}
		{
		}

		/// @brief Trivially copies a string view.
		/// @param rhs String view to copy.
		[[nodiscard]] constexpr basic_zstring_view(const basic_zstring_view& rhs) noexcept = default;

		/// @brief Trivially copies a string view.
		/// @param rhs String view to copy.
		/// @return Reference to `*this`.
		constexpr basic_zstring_view& operator=(const basic_zstring_view& rhs) noexcept = default;

		/// @}
		/// @name Element access
		/// @{

		/// @brief Returns a character in the string.
		/// @param index Index of the character within the string.
		/// @pre `index < length()`.
		/// @return Reference to a character within the string.
		[[nodiscard]] constexpr const_reference operator[](size_type index) const noexcept
		{
			return m_begin[index];
		}

		/// @brief Returns a character in the string.
		/// @param index Index of the character within the string.
		/// @pre `index < length()`.
		/// @return Reference to a character within the string.
		[[nodiscard]] constexpr const_reference at(size_type index) const noexcept
		{
			return m_begin[index];
		}

		/// @brief Returns the first character in the string.
		/// @pre `!this->empty()`.
		/// @return Reference to the first character in the string.
		[[nodiscard]] constexpr const_reference front() const noexcept
		{
			return *m_begin;
		}

		/// @brief Returns a pointer to the raw data of the string.
		/// @return Pointer to the first character in the string.
		[[nodiscard]] constexpr const_pointer data() const noexcept
		{
			return m_begin;
		}

		/// @brief Returns a pointer to the raw C-string.
		/// @return Pointer to the first character in the string.
		[[nodiscard]] constexpr const_pointer c_str() const noexcept
		{
			return m_begin;
		}

		/// @brief Converts the view into a standard string view.
		/// @return Standard string view equivalent to `*this`.
		[[nodiscard]] constexpr operator std::basic_string_view<CharT, Traits>() const noexcept
		{
			return !empty() ? m_begin : std::basic_string_view<CharT, Traits>{};
		}

		/// @brief Converts the view into a standard path.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Standard path equivalent to `*this`.
		[[nodiscard]] explicit operator std::filesystem::path() const
		{
			return std::filesystem::path{c_str()};
		}

		/// @}
		/// @name Iterators
		/// @{

		/// @brief Returns an iterator to the beginning of the string.
		/// @return Iterator to the beginning of the string.
		[[nodiscard]] constexpr iterator begin() const noexcept
		{
			return iterator{m_begin};
		}

		/// @brief Returns an iterator sentinel to the end of the string.
		/// @return Iterator sentinel to the end of the string.
		[[nodiscard]] constexpr end_sentinel end() const noexcept
		{
			return end_sentinel{};
		}

		/// @}
		/// @name Capacity
		/// @{

		/// @brief Checks whether the string view is empty.
		/// @return `true` if the view points to `nullptr` or an empty string, `false` otherwise.
		[[nodiscard]] constexpr bool empty() const noexcept
		{
			return !m_begin || Traits::eq(*m_begin, CharT{});
		}

		/// @brief Returns the length of the string view.
		/// @complexity Linear time with respect to the length of the string view.
		/// @return Length of the string view.
		[[nodiscard]] constexpr usize length() const noexcept
		{
			return std::ranges::distance(begin(), end());
		}

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Moves the start of the view forward.
		/// @param n Number of characters to move the start of the view forward by.
		constexpr void remove_prefix(size_type n) noexcept
		{
			m_begin += n;
		}

		/// @}
		/// @name Operations
		/// @{

		/// @brief Creates a sub-string view.
		/// @param pos Starting position of the sub-string within the string.
		/// @return Sub-string starting at `pos`.
		[[nodiscard]] constexpr basic_zstring_view substr(size_type pos = 0) const noexcept
		{
			return m_begin + pos;
		}

		/// @}

	  private:
		/// @brief Pointer to a NUL-terminated string.
		const_pointer m_begin{nullptr};
	};

	/// @ingroup zstring_view
	/// @brief NUL-terminated 8-bit character string view.
	using zstring_view = basic_zstring_view<char>;

	/// @ingroup zstring_view
	/// @brief NUL-terminated wide character string view.
	using wzstring_view = basic_zstring_view<wchar_t>;

	inline namespace literals
	{
		/// @ingroup zstring_view
		/// @brief Namespace containing NUL-terminated string view literals.
		inline namespace zstring_view_literals
		{
			/// @brief Constructs a null-terminated string view literal.
			/// @param string Base C-string literal.
			/// @return String view literal wrapped in `tr::zstring_view`.
			[[nodiscard]] constexpr zstring_view operator""_zsv(const char* string, std::size_t) noexcept
			{
				return string;
			}
		} // namespace zstring_view_literals
	} // namespace literals

	//

	/// @ingroup zstring_view
	/// @brief Compares NUL-terminated string views.
	/// @tparam CharT Character type used by the strings.
	/// @tparam Traits Character traits used by the strings.
	/// @param lhs, rhs String views to compare.
	/// @return Ordering of the string views.
	template <typename CharT, typename Traits>
	[[nodiscard]] constexpr std::strong_ordering operator<=>(basic_zstring_view<CharT, Traits> lhs,
															 std::type_identity_t<basic_zstring_view<CharT, Traits>> rhs) noexcept
	{
		typename basic_zstring_view<CharT, Traits>::iterator lhs_it{lhs.begin()};
		typename basic_zstring_view<CharT, Traits>::iterator rhs_it{rhs.begin()};
		while (lhs_it != lhs.end() && rhs_it != rhs.end()) {
			const bool equal{Traits::eq(*lhs_it, *rhs_it)};
			if (!equal) {
				const bool lt{Traits::lt(*lhs_it, *rhs_it)};
				return lt ? std::strong_ordering::less : std::strong_ordering::greater;
			}
			++lhs_it, ++rhs_it;
		}
		return lhs_it != lhs.end()   ? std::strong_ordering::greater
			   : rhs_it != rhs.end() ? std::strong_ordering::less
									 : std::strong_ordering::equal;
	}

	/// @ingroup zstring_view
	/// @brief Checks NUL-terminated string views for equality.
	/// @tparam CharT Character type used by the strings.
	/// @tparam Traits Character traits used by the strings.
	/// @param lhs, rhs String views to compare.
	/// @return `true` if the strings the views point to are equal, `false` otherwise.
	template <typename CharT, typename Traits>
	[[nodiscard]] constexpr bool operator==(basic_zstring_view<CharT, Traits> lhs,
											std::type_identity_t<basic_zstring_view<CharT, Traits>> rhs) noexcept
	{
		typename basic_zstring_view<CharT, Traits>::iterator lhs_it{lhs.begin()};
		typename basic_zstring_view<CharT, Traits>::iterator rhs_it{rhs.begin()};
		while (lhs_it != lhs.end() && rhs_it != rhs.end()) {
			const bool equal{Traits::eq(*lhs_it++, *rhs_it++)};
			if (!equal) {
				return false;
			}
		}
		return lhs_it == lhs.end() && rhs_it == rhs.end();
	}

	/// @ingroup zstring_view
	/// @brief Output stream formatter for NUL-terminated string views.
	/// @tparam CharT Character type used by the string.
	/// @tparam Traits Character traits used by the string.
	/// @param os Output stream.
	/// @param string String view to output.
	/// @return Reference to `os`.
	template <typename CharT, typename Traits>
	std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os, basic_zstring_view<CharT, Traits> string)
	{
		return os << string.c_str();
	}

	/// @ingroup zstring_view
	/// @brief Path appending operator for NUL-terminated string views.
	/// @tparam CharT Character type used by the string.
	/// @tparam Traits Character traits used by the string.
	/// @param lhs Path to append to.
	/// @param rhs String to append onto the path.
	/// @return Appended-to path.
	template <typename CharT, typename Traits>
	[[nodiscard]] std::filesystem::path operator/(const std::filesystem::path& lhs, basic_zstring_view<CharT, Traits> rhs)
	{
		return lhs / rhs.c_str();
	}

	/// @ingroup zstring_view
	/// @brief Path appending operator for NUL-terminated string views.
	/// @tparam CharT Character type used by the string.
	/// @tparam Traits Character traits used by the string.
	/// @param lhs Path to append to.
	/// @param rhs String to concatenate onto the path.
	/// @return Reference to `lhs`.
	template <typename CharT, typename Traits>
	std::filesystem::path& operator/=(std::filesystem::path& lhs, basic_zstring_view<CharT, Traits> rhs)
	{
		return lhs /= rhs.c_str();
	}

	/// @ingroup zstring_view
	/// @brief Path concatenation operator for NUL-terminated string views.
	/// @tparam CharT Character type used by the string.
	/// @tparam Traits Character traits used by the string.
	/// @param lhs Path to concatenate to.
	/// @param rhs String to concatenate onto the path.
	/// @return Reference to `lhs`.
	template <typename CharT, typename Traits>
	std::filesystem::path& operator+=(std::filesystem::path& lhs, basic_zstring_view<CharT, Traits> rhs)
	{
		return lhs += rhs.c_str();
	}
} // namespace tr

//

#ifndef TR_DOXYGEN
/// @ingroup zstring_view
/// @brief Designates basic_zstring_view as a view.
template <typename CharT, typename Traits>
inline constexpr bool std::ranges::enable_view<tr::basic_zstring_view<CharT, Traits>> = true;

/// @ingroup zstring_view
/// @brief Designates basic_zstring_view as a borrowed range.
template <typename CharT, typename Traits>
inline constexpr bool std::ranges::enable_borrowed_range<tr::basic_zstring_view<CharT, Traits>> = true;
#endif

//

/// @ingroup zstring_view
/// @brief Formatter for NUL-terminated string views.
template <typename CharT, typename Traits>
struct std::formatter<tr::basic_zstring_view<CharT, Traits>, CharT> : std::formatter<std::basic_string_view<CharT, Traits>, CharT>
{
};

#ifndef TR_DOXYGEN
/// @ingroup zstring_view
/// @brief NUL-terminated string view hasher.
template <typename CharT, typename Traits>
struct boost::hash<tr::basic_zstring_view<CharT, Traits>> : boost::hash<std::basic_string_view<CharT, Traits>>
{
};
#endif

/// @ingroup zstring_view
/// @brief NUL-terminated string view binary writer.
template <typename CharT, typename Traits>
struct tr::binary_writer<tr::basic_zstring_view<CharT, Traits>> : binary_writer<std::basic_string_view<CharT, Traits>>
{
};