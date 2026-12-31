/// @file
/// @brief Provides clipboard utilities.

/// @ingroup sysgfx
/// @defgroup clipboard Clipboard
/// @brief Provides clipboard utilities.

#pragma once
#include <tr/utility/zstring_view.hpp>

//

namespace tr
{
	/// @ingroup clipboard
	/// @brief Error thrown when clipboard setting fails.
	class set_clipboard_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a clipboard setting error.
		[[nodiscard]] set_clipboard_error() noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"Clipboard setting error"`.
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Description of the error.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Always empty.
		[[nodiscard]] std::string_view details() const noexcept override;

		/// @}

	  private:
		/// @brief Description of the error.
		std::string_view m_description;
	};

	//

	/// @ingroup clipboard
	/// @brief Checks whether the clipboard is empty.
	/// @threadsafety This function should only be called on the main thread.
	/// @return `true` if the clipboard is empty, `false` otherwise.
	[[nodiscard]] bool clipboard_empty() noexcept;

	/// @ingroup clipboard
	/// @brief Returns a copy of the clipboard text.
	/// @threadsafety This function should only be called on the main thread.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return Copy of the clipboard text stored in a string, may be empty.
	[[nodiscard]] std::string clipboard_text();

	/// @ingroup clipboard
	/// @brief Sets the clipboard text.
	/// @param text Text to set the clipboard to.
	/// @threadsafety This function should only be called on the main thread.
	/// @exception set_clipboard_error If setting the clipboard failed.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	void set_clipboard_text(zstring_view text);
} // namespace tr