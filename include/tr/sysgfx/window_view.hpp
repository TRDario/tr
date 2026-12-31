/// @file
/// @brief Provides a non-owning window view class.

#pragma once
#include <tr/utility/exception.hpp>
#include <tr/utility/zstring_view.hpp>

namespace tr
{
	class bitmap;
	class display_view;
	enum class mouse_mode : bool;
} // namespace tr

struct SDL_Window;

//

namespace tr
{
	/// @ingroup window
	/// @brief Error thrown when a window operation fails.
	class window_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a window error.
		/// @param description Description of the error.
		[[nodiscard]] window_error(std::string&& description) noexcept;

		/// @brief Constructs a window error.
		/// @tparam DescriptionFormatArgs Types of the formatting arguments.
		/// @param description_format_string Description format string.
		/// @param description_format_args Description formatting arguments.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		template <typename... DescriptionFormatArgs>
		[[nodiscard]] explicit window_error(std::format_string<DescriptionFormatArgs...> description_format_string,
											DescriptionFormatArgs&&... description_format_args)
			: window_error{std::format(description_format_string, std::forward<DescriptionFormatArgs>(description_format_args)...)}
		{
		}

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"Window error"`.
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

	//

	/// @ingroup window
	/// @brief Vertical synchronisation configuration.
	enum class vsync : i8
	{
		/// @brief Vertical synchronisation is enabled, but late swaps happen immediately instead of waiting for the next retrace.
		/// @hideinitializer
		adaptive = -1,

		/// @brief Vertical synchronisation is disabled.
		disabled,

		/// @brief Vertical synchronisation is enabled.
		enabled
	};

	/// @ingroup window
	/// @brief Window display mode.
	enum class display_mode : bool
	{
		/// @brief Windowed display mode.
		windowed,

		/// @brief Borderless fullscreen display mode.
		fullscreen
	};

	//

	/// @ingroup window
	/// @brief Non-owning view to a window.
	/// @details
	/// `tr::window_view` objects act as lightweight references to windows managed by `tr::window` objects, and are intended to be passed
	/// around by value.
	///
	/// There is no such thing as an 'empty' window view, and creating a view over an empty `tr::window` object is not valid.
	/// @invalidation A window view is invalidated when an operation invalidates the window it refers to.
	/// @threadsafety Almost all operations on `tr::window_view` objects are limited to the main thread of the application.
	class window_view
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @cond sdl_interop
		/// @brief Constructs a window view.
		/// @param window Underlying SDL window pointer.
		/// @pre `window` cannot be `nullptr`.
		[[nodiscard]] explicit window_view(SDL_Window* window) noexcept;
		/// @endcond

		/// @brief Constructs a window view by copying from another window view.
		/// @details Window views are trivially copyable.
		/// @param rhs Window view to copy from.
		[[nodiscard]] window_view(const window_view& rhs) noexcept = default;

		/// @brief Replaces the window view with a view to another window.
		/// @details Window views are trivially copyable.
		/// @param rhs Window view to copy from.
		/// @return Reference to `*this`.
		[[nodiscard]] window_view& operator=(const window_view& rhs) noexcept = default;

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Sets the title of the window.
		/// @param title New window title string.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the window title failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_title(zstring_view title) const;

		/// @brief Sets the icon of the window.
		/// @param bitmap Icon bitmap.
		/// @pre `bitmap` must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the window icon failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_icon(const bitmap& bitmap) const;

		/// @brief Sets the size of the window.
		/// @details
		/// The actual pixel size of the window may differ from the size in window units according to the pixel density of the window.
		///
		/// If the window is fullscreen, this function has no effect.
		///
		/// This request may be asynchronous and the new window size may not have necessarily been applied by the return of this function.
		///
		/// When the window size changes, a `tr::backbuffer_resize_event` event will be emitted with the new dimensions of the window's
		/// backbuffer. Note that the new dimensions may not match the exact size requested, as the windowing system could restrict the
		/// window size or outright deny the request.
		///
		/// After the resize, an attempt will be made to center the window on the screen, but this is not guaranteed to work, and fails
		/// silently.
		/// @param size New size of the window in window units.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the size of the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_size(glm::ivec2 size) const;

		/// @brief Sets the position of the window.
		/// @details
		/// If the window is fullscreen, this function may be used to change the display the window is on.
		///
		/// This request may be asynchronous and the new window position may not have necessarily been applied by the return of this
		/// function.
		///
		/// When the window position changes, a `tr::window_move_event` event will be emitted with the new position of the window. Note that
		/// the new position may not match the exact coordinates requested, as the windowing system could restrict the positioning of the
		/// window or outright deny the request.
		/// @param position New position of the window in desktop space (or a global/display special position value).
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the size of the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_position(glm::ivec2 position) const;

		/// @brief Sets the window's display mode.
		/// @details
		/// This request may be asynchronous and the new display mode may not have necessarily been applied by the return of this function.
		///
		/// Note that, as this is just a request, this can be denied by the windowing system.
		/// @param display_mode New display mode of the window.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the display mode of the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_display_mode(tr::display_mode display_mode) const;

		/// @brief Unhides the window.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If showing the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void show() const;

		/// @brief Hides the window.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If hiding the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void hide() const;

		/// @brief Raises the window to have input focus.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If raising the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void raise() const;

		/// @brief Sets the window's vertical synchronisation configuration.
		/// @details `vsync::adaptive` may fall back to `vsync::enabled`.
		/// @param vsync Vertical synchronisation configuration to set.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the vertical synchronisation configuration failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_vsync(vsync vsync) const;

		/// @brief Enables the sending of text input events in the window.
		/// @threadsafety This function should only be called on the main thread.
		void enable_text_input() const noexcept;

		/// @brief Disables the sending of text input events in the window.
		/// @threadsafety This function should only be called on the main thread.
		void disable_text_input() const noexcept;

		/// @brief Sets the mouse mode within the window.
		/// @param mode Mouse mode to set.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the mouse mode failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_mouse_mode(mouse_mode mode) const;

		/// @brief Swaps the window's front- and backbuffer.
		/// @threadsafety This function should only be called on the main thread.
		void flip_backbuffer() const noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the title of the window.
		/// @threadsafety This function should only be called on the main thread.
		/// @post The title string view is guaranteed to stay valid until the title is changed or the window is destroyed.
		/// @return Title of the window.
		[[nodiscard]] zstring_view title() const noexcept;

		/// @brief Returns the size of the window in window units.
		/// @details The actual pixel size of the window may differ from the size in window units according to the pixel density of the
		/// window.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If getting the size of the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Size of the window in window units.
		[[nodiscard]] glm::ivec2 size() const;

		/// @brief Returns the size of the window's backbuffer in pixels.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If getting the size of the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Size of the window's backbuffer in pixels.
		[[nodiscard]] glm::ivec2 backbuffer_size() const;

		/// @brief Returns the window's pixel density factor.
		/// @details This is a ratio of pixel size to window size. For example, if the window is 1920x1080 and it has a high density
		/// backbuffer of 3840x2160 pixels, it would have a pixel density of 2.0.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If getting the pixel density of the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Pixel density factor of the window.
		[[nodiscard]] float pixel_density() const;

		/// @brief Returns a view to the display the window is on.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If getting the display the window is on failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return View to the display the window is on.
		[[nodiscard]] display_view display() const;

		/// @brief Returns the display mode of the window.
		/// @threadsafety This function should only be called on the main thread.
		/// @return Display mode of the window.
		[[nodiscard]] tr::display_mode display_mode() const noexcept;

		/// @brief Checks whether the window is maximized.
		/// @threadsafety This function should only be called on the main thread.
		/// @return `true` if the window is maximized, `false` otherwise.
		[[nodiscard]] bool maximized() const noexcept;

		/// @brief Checks whether the window is minimized.
		/// @threadsafety This function should only be called on the main thread.
		/// @return `true` if the window is minimized, `false` otherwise.
		[[nodiscard]] bool minimized() const noexcept;

		/// @brief Checks whether the window has input focus.
		/// @threadsafety This function should only be called on the main thread.
		/// @return `true` if the window has input focus, `false` otherwise.
		[[nodiscard]] bool has_focus() const noexcept;

		/// @cond sdl_interop
		/// @brief Returns a pointer to the underlying SDL window.
		/// @return Pointer to the underlying SDL window.
		[[nodiscard]] SDL_Window* sdl_window() const noexcept;
		/// @endcond

		/// @}

	  private:
		/// @brief Underlying SDL window pointer.
		SDL_Window* m_window;
	};
} // namespace tr

//

/// @ingroup window
/// @brief Vertical synchronisation configuration formatter.
template <>
struct std::formatter<tr::vsync>
{
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() != context.end() && *context.begin() != '}') {
			throw std::format_error{"Invalid vertical synchronisation configuration specification."};
		}
		return context.begin();
	}

	/// @brief Formats a vertical synchronisation configuration.
	/// @tparam FormatContext Formatting context type.
	/// @param vsync Vertical synchronisation configuration to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(tr::vsync vsync, FormatContext& context) const
	{
		switch (vsync) {
		case tr::vsync::adaptive:
			return std::format_to(context.out(), "adaptive");
		case tr::vsync::disabled:
			return std::format_to(context.out(), "disabled");
		case tr::vsync::enabled:
			return std::format_to(context.out(), "enabled");
		default:
			return std::format_to(context.out(), "<invalid vertical synchronization configuration>");
		}
	}
};

/// @ingroup window
/// @brief Display mode formatter.
template <>
struct std::formatter<tr::display_mode>
{
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() != context.end() && *context.begin() != '}') {
			throw std::format_error{"Invalid display mode specification."};
		}
		return context.begin();
	}

	/// @brief Formats a display mode.
	/// @tparam FormatContext Formatting context type.
	/// @param display_mode Display mode to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(tr::display_mode display_mode, FormatContext& context) const
	{
		switch (display_mode) {
		case tr::display_mode::windowed:
			return std::format_to(context.out(), "windowed");
		case tr::display_mode::fullscreen:
			return std::format_to(context.out(), "fullscreen");
		default:
			TR_UNREACHABLE;
		}
	}
};