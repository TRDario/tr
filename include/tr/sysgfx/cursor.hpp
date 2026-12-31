/// @file
/// @brief Provides `tr::cursor` and related functionality.

#pragma once
#include <tr/utility/exception.hpp>

/// @ingroup sysgfx
/// @defgroup cursor Cursors
/// @brief Provides `tr::cursor` and related functionality.

struct SDL_Cursor;
namespace tr
{
	class bitmap;
} // namespace tr

//

namespace tr
{
	/// @ingroup cursor
	/// @brief Error thrown when a cursor operation fails.
	class cursor_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a cursor error.
		/// @param description Description of the error.
		[[nodiscard]] cursor_error(std::string_view description) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"Cursor error"`.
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

		/// @brief Details of the error.
		std::string_view m_details;
	};

	/// @ingroup cursor
	/// @brief System mouse cursor icon.
	enum class cursor_icon
	{
		/// @brief Default arrow cursor.
		arrow,

		/// @brief I-shaped cursor.
		ibeam,

		/// @brief Waiting cursor.
		wait,

		/// @brief Crosshair cursor.
		crosshair,

		/// @brief Waiting arrow cursor.
		wait_arrow,

		/// @brief Resizing (northwest-southeast) cursor.
		size_nwse,

		/// @brief Resizing (northeast-southwest) cursor.
		size_nesw,

		/// @brief Resizing (west-east) cursor.
		size_we,

		/// @brief Resizing (north-south) cursor.
		size_ns,

		/// @brief Resizing (all directions) cursor.
		size_all,

		/// @brief Forbidden action cursor.
		no,

		/// @brief Pointing hand cursor.
		hand
	};

	/// @ingroup cursor
	/// @brief Container managing a mouse cursor image.
	/// @details
	/// `tr::cursor` objects manage mouse cursor images, which may be generated from pre-existing system cursor icons, or custom bitmaps.
	class cursor
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a default mouse cursor.
		[[nodiscard]] constexpr cursor() noexcept = default;

		/// @brief Constructs a system cursor.
		/// @param icon Icon to use.
		/// @threadsafety This function should only be called from the main thread.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] cursor(cursor_icon icon);

		/// @brief Constructs a cursor from a bitmap.
		/// @details `bitmap` does not have to remain valid after the cursor is constructed.
		/// @param bitmap Cursor bitmap.
		/// @param focus Focus point on the bitmap.
		/// @pre `bitmap` must not be empty.
		/// @threadsafety This function should only be called from the main thread.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] cursor(const bitmap& bitmap, glm::ivec2 focus);

		/// @brief Cursors are not copyable.
		cursor(const cursor&) = delete;

		/// @brief Cursors are not copyable.
		cursor& operator=(const cursor&) = delete;

		/// @brief Constructs a cursor by moving the contents of `rhs`.
		/// @param rhs Cursor to move from.
		/// @post `rhs` is replaced with a default cursor after the move.
		[[nodiscard]] cursor(cursor&& rhs) noexcept;

		/// @brief Replaces the cursor with one moved from `rhs`.
		/// @param rhs Cursor to move from.
		/// @post `rhs` is replaced with a default cursor after the move.
		/// @return Reference to `*this`.
		cursor& operator=(cursor&& rhs) noexcept = default;

		/// @brief Destroys the cursor.
		/// @threadsafety This function should only be called on the main thread.
		~cursor() noexcept = default;

		/// @}
		/// @name Observers
		/// @{

		/// @cond sdl_interop
		/// @brief Returns a pointer to the underlying SDL cursor.
		/// @return Pointer to the underlying SDL cursor.
		[[nodiscard]] SDL_Cursor* sdl_cursor() const noexcept;
		/// @endcond

		/// @}

	  private:
		/// @brief SDL cursor deleter.
		struct sdl_cursor_deleter
		{
			/// @brief Deletes an SDL cursor.
			/// @param cursor Pointer to the cursor.
			static void operator()(SDL_Cursor* cursor) noexcept;
		};

		//

		/// @brief Managed pointer to an SDL cursor.
		std::unique_ptr<SDL_Cursor, sdl_cursor_deleter> m_cursor;
	};

	/// @ingroup cursor
	/// @brief Default mouse cursor.
	inline constexpr cursor default_cursor;

	//

	/// @ingroup cursor
	/// @brief Shows the cursor.
	/// @threadsafety This function should only be called from the main thread.
	/// @exception cursor_error If showing the cursor failed.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	void show_cursor();

	/// @ingroup cursor
	/// @brief Hides the cursor.
	/// @threadsafety This function should only be called from the main thread.
	/// @exception cursor_error If hiding the cursor failed.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	void hide_cursor();

	/// @ingroup cursor
	/// @brief Sets the mouse cursor.
	/// @details `cursor` does not have to stay valid after it is set.
	/// @param cursor Cursor to set.
	/// @threadsafety This function should only be called from the main thread.
	/// @exception cursor_error If setting the cursor failed.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	void set_cursor(const cursor& cursor);
} // namespace tr