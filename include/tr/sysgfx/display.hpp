/// @file
/// @brief Provides display querying functions.

/// @ingroup sysgfx
/// @defgroup display Display
/// @brief Provides display querying functions.

#pragma once
#include <tr/utility/exception.hpp>
#include <tr/utility/rectangle.hpp>
#include <tr/utility/zstring_view.hpp>

//

namespace tr
{
	/// @ingroup display
	/// @brief Error thrown when a display operation fails.
	class display_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a display error.
		/// @param description Description of the error.
		[[nodiscard]] display_error(std::string&& description) noexcept;

		/// @brief Constructs a display error.
		/// @tparam DescriptionFormatArgs Types of the formatting arguments.
		/// @param description_format_string Description format string.
		/// @param description_format_args Description formatting arguments.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		template <typename... DescriptionFormatArgs>
		[[nodiscard]] explicit display_error(std::format_string<DescriptionFormatArgs...> description_format_string,
											 DescriptionFormatArgs&&... description_format_args)
			: display_error{std::format(description_format_string, std::forward<DescriptionFormatArgs>(description_format_args)...)}
		{
		}

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"Display error"`.
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Description of the error.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Details of the error.
		[[nodiscard]] std::string_view details() const noexcept override;

		/// @}

	  private:
		/// @brief Description of the error.
		std::string m_description;

		/// @brief Details of the error.
		std::string_view m_details;
	};

	/// @ingroup display
	/// @brief View to a display for querying purposes.
	/// @invalidation A display view is invalidated when the associated display is disconnected.
	class display_view
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @cond sdl_interop
		/// @brief Constructs a display view by wrapping a raw display ID.
		/// @param id ID uniquely identifying the display.
		[[nodiscard]] display_view(u32 id) noexcept;
		/// @endcond

		/// @brief Constructs a display view by copying from another display view.
		/// @details Display views are trivially copyable.
		/// @param rhs Display view to copy from.
		[[nodiscard]] display_view(const display_view& rhs) noexcept = default;

		/// @brief Replaces the display view with a view to another display.
		/// @details Display views are trivially copyable.
		/// @param rhs Display view to copy from.
		/// @return Reference to `*this`.
		display_view& operator=(const display_view& rhs) noexcept = default;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the display.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception display_error If getting the name of the display failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Name of the display.
		[[nodiscard]] zstring_view name() const;

		/// @brief Returns the native size of the display.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception display_error If getting the size of the display failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Native size of the display.
		[[nodiscard]] glm::ivec2 size() const;

		/// @brief Returns the native refresh rate of the display.
		/// @note May return 0 if the refresh rate of the display is unspecified.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception display_error If getting the refresh rate of the display failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Native refresh rate of the display.
		[[nodiscard]] float refresh_rate() const;

		/// @brief Returns the bounds of the display.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception display_error If getting the bounds of the display failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Bounds of the display.
		[[nodiscard]] rectangle<int> bounds() const;

		/// @brief Returns the usable bounds of the display.
		/// @details The usable bounds of the display are the part of the bounds that aren't reserved by the system (for example, for the
		/// taskbar).
		/// @threadsafety This function should only be called on the main thread.
		/// @exception display_error If getting the usable bounds of the display failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Usable bounds of the display.
		[[nodiscard]] rectangle<int> usable_bounds() const;

		/// @brief Returns a centered window position for this display.
		/// @return Centered window position for this display.
		[[nodiscard]] glm::ivec2 centered_window_position() const noexcept;

		/// @brief Returns an undefined window position for this display.
		/// @return Undefined window position for this display.
		[[nodiscard]] glm::ivec2 undefined_window_position() const noexcept;

		/// @}
	  private:
		/// @brief ID uniquely identifying the display.
		u32 m_id;
	};

	/// @ingroup display
	/// @brief Returns a list of displays.
	/// @threadsafety This function should only be called on the main thread.
	/// @exception display_error If getting the list of displays failed.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return List of display views.
	[[nodiscard]] std::vector<display_view> displays();

	/// @ingroup display
	/// @brief Returns a view to the primary display.
	/// @threadsafety This function should only be called on the main thread.
	/// @exception display_error If getting the primary display failed.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return View to the primary display.
	[[nodiscard]] display_view primary_display();

	/// @ingroup display
	/// @brief Returns the maximum globally supported MSAA factor.
	/// @threadsafety This function should only be called on the main thread.
	/// @return Maximum supported MSAA factor.
	[[nodiscard]] u8 max_msaa() noexcept;
} // namespace tr
