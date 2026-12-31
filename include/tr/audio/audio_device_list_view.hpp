/// @file
/// @brief Provides `tr::available_audio_devices()` and the associated range.

#pragma once
#include <tr/utility/zstring_view.hpp>

//

namespace tr
{
	/// @brief Audio device list view iterator.
	class audio_device_list_view_iterator
	{
	  public:
		/// @name Iterator traits
		/// @{

		/// @brief Value type used by the iterator.
		using value_type = zstring_view;

		/// @brief Pointer type used by the iterator.
		using pointer = value_type*;

		/// @brief Constant pointer type used by the iterator.
		using const_pointer = const value_type*;

		/// @brief Reference type used by the iterator.
		using reference = value_type&;

		/// @brief Constant reference type used by the iterator.
		using const_reference = const value_type&;

		/// @brief Size type used by the iterator.
		using size_type = std::size_t;

		/// @brief Differenec type used by the iterator.
		using difference_type = std::ptrdiff_t;

		/// @brief Iterator category of the iterator.
		using iterator_category = std::forward_iterator_tag;

		/// @brief Iterator concept of the iterator.
		using iterator_concept = std::forward_iterator_tag;

		/// @}
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an audio device list view iterator.
		/// @param view NUL-terminated string view to an audio device name.
		[[nodiscard]] audio_device_list_view_iterator(zstring_view view) noexcept;

		/// @}
		/// @name Operators
		/// @{

		/// @brief Dereferences the iterator.
		/// @return View to the string the iterator refers to.
		[[nodiscard]] value_type operator*() const noexcept;

		/// @brief Dereferences the iterator.
		/// @return Pointer to the string the iterator refers to.
		[[nodiscard]] const_pointer operator->() const noexcept;

		/// @brief Pre-increments the iterator.
		/// @return Reference to `*this`.
		audio_device_list_view_iterator& operator++() noexcept;

		/// @brief Post-increments the iterator.
		/// @return Iterator equal to `*this` before it was incremented.
		audio_device_list_view_iterator operator++(int) noexcept;

		/// @}

	  private:
		/// @brief NUL-terminated string view to the current audio device name.
		zstring_view m_view;
	};

	/// @brief Audio device list end sentinel.
	struct audio_device_list_view_end_sentinel
	{
	};

	//

	/// @ingroup audio_device
	/// @brief Compares two audio device list iterators.
	/// @param lhs, rhs Iterators to compare.
	/// @return Ordering of the iterators.
	[[nodiscard]] std::strong_ordering operator<=>(audio_device_list_view_iterator lhs, audio_device_list_view_iterator rhs) noexcept;

	/// @ingroup audio_device
	/// @brief Compares two audio device list iterators for equality.
	/// @param lhs, rhs Iterators to compare.
	/// @return Whether the iterators are equal.
	[[nodiscard]] bool operator==(audio_device_list_view_iterator lhs, audio_device_list_view_iterator rhs) noexcept;

	/// @ingroup audio_device
	/// @brief Compares an audio device list iterator to an end sentinel.
	/// @return `true` if the iterator is at the end of the range, false otherwise.
	[[nodiscard]] bool operator==(audio_device_list_view_iterator it, audio_device_list_view_end_sentinel) noexcept;

	//

	/// @ingroup audio_device
	/// @brief View holding available audio device names.
	using audio_device_list_view = std::ranges::subrange<audio_device_list_view_iterator, audio_device_list_view_end_sentinel>;

	/// @ingroup audio_device
	/// @brief Returns a view to the list of available audio devices.
	/// @return List of valid audio device names.
	[[nodiscard]] audio_device_list_view available_audio_devices() noexcept;

} // namespace tr