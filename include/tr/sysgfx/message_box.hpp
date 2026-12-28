/// @file
/// @brief Provides `tr::show_message_box()` and related datatypes.

/// @ingroup sysgfx
/// @defgroup message_box Message boxes
/// @brief Provides `tr::show_message_box()` and related datatypes.

#pragma once
#include <tr/utility/zstring_view.hpp>

//

namespace tr
{
	/// @ingroup message_box
	/// @brief Message box type.
	enum class message_box_type : unsigned int
	{
		/// @brief Error message box.
		/// @hideinitializer
		error = 16,

		/// @brief Warning message box.
		/// @hideinitializer
		warning = 32,

		/// @brief Information message box.
		/// @hideinitializer
		info = 64
	};

	/// @ingroup message_box
	/// @brief Message box button layout.
	enum class message_box_layout
	{
		/// @brief Message box with a single "OK" button.
		ok,

		/// @brief Message box with "Yes" and "No" buttons.
		yes_no,

		/// @brief Message box with "Yes", "No" and "Cancel" buttons.
		yes_no_cancel
	};

	/// @ingroup message_box
	/// @brief Message box selection.
	enum class message_box_button
	{
		/// @brief User pressed "OK" or dismissed a `message_box_layout::ok` message box.
		/// @hideinitializer
		ok = 0,

		/// @brief User pressed "Yes".
		/// @hideinitializer
		yes = 0,

		/// @brief User pressed "No" or dismissed a `message_box_layout::yes_no` message box.
		no,

		/// @brief User pressed "Cancel" or dismissed a `message_box_layout::yes_no_cancel` message box.
		cancel
	};

	//

	/// @ingroup message_box
	/// @brief Shows a message box.
	/// @details If an error occurs while showing the message box, a default value is returned. This value is `tr::message_box_button::ok`
	/// for `tr::message_box_layout::ok`, `tr::message_box_button::no` for `tr::message_box_layout::yes_no`, and
	/// `tr::message_box_button::cancel` for `tr::message_box_layout::yes_no_cancel`,
	/// @param type Message box type.
	/// @param layout Message box layout.
	/// @param title Message box title.
	/// @param message Message box message.
	/// @threadsafety This function should only be called on the main thread.
	/// @return Button the user pressed.
	message_box_button show_message_box(message_box_type type, message_box_layout layout, zstring_view title,
										zstring_view message) noexcept;
} // namespace tr