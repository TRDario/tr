/// @file
/// @brief Provides window classes and related datatypes.

#pragma once
#include <tr/sysgfx/window_view.hpp>

//

/// @cond implementation_details
/// @ingroup window
/// @brief Default value of tr::window_parameters::debug_graphics_context.
/// @hideinitializer
#ifdef TR_ENABLE_ASSERTS
#define TR_DEBUG_GRAPHICS_CONTEXT_DEFAULT true
#else
#define TR_DEBUG_GRAPHICS_CONTEXT_DEFAULT false
#endif
/// @endcond

namespace tr
{
	/// @ingroup window
	/// @brief Error thrown when opening a window fails.
	class window_open_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a window opening error.
		[[nodiscard]] explicit window_open_error() noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"Window opening error"`.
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
		std::string m_description;
	};

	//

	/// @ingroup window
	/// @brief Initial window size sentinel marking a window as maximized.
	/// @hideinitializer
	constexpr glm::ivec2 maximized{};

	/// @ingroup window
	/// @brief Initial minimum window size sentinel marking a window as not resizable.
	/// @hideinitializer
	constexpr glm::ivec2 not_resizable{};

	/// @ingroup window
	/// @brief Centered window position on the primary display.
	/// @hideinitializer
	constexpr glm::ivec2 centered_window_position{0x2FFF0000};

	/// @ingroup window
	/// @brief Undefined window position on the primary display.
	/// @hideinitializer
	constexpr glm::ivec2 undefined_window_position{0x1FFF0000};

	//

	/// @ingroup window
	/// @brief Window construction parameters.
	struct window_parameters
	{
		/// @brief Initial display mode of the window.
		display_mode display_mode{display_mode::windowed};

		/// @brief Initial size of the window (or `tr::maximized`).
		/// @details This is only a hint and may not be respected by the windowing system.
		glm::ivec2 size{maximized};

		/// @brief Initial minimum size of the window when resizing (or `tr::not_resizable`).
		glm::ivec2 min_size{not_resizable};

		/// @brief Initial position of the window in desktop space (or a global/display special position value).
		/// @details This is only a hint and may not be respected by the windowing system.
		glm::ivec2 position{undefined_window_position};

		/// @brief Whether graphics contexts associated with the window should be debug contexts.
		bool debug_graphics_context{TR_DEBUG_GRAPHICS_CONTEXT_DEFAULT};

		/// @brief Enables the use of depth and stencil buffers on graphics contexts associated with the window.
		bool enable_depth_stencil{false};

		/// @brief The number of samples used around a pixel for multisampled anti-aliasing on graphics contexts associated with the window.
		u8 multisamples{0};
	};

	//

	/// @ingroup window
	/// @brief Object representing an application window.
	/// @details
	/// `tr::window` objects manage application windows. No two `tr::window` objects may represent the same application window.
	/// `tr::window_view` objects may be used to refer to existing application windows without ownership semantics.
	///
	/// `tr::window` objects may be 'empty', i.e. in a state where they do not actually represent any application window. Most operations
	/// aren't allowed on empty `tr::window` objects.
	/// @threadsafety Almost all operations on `tr::window` objects are limited to the main thread of the application.
	class window
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty window.
		[[nodiscard]] window() noexcept = default;

		/// @brief Constructs a window.
		/// @param title Initial window title.
		/// @param parameters Initial window parameters.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_open_error If opening the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] explicit window(zstring_view title, window_parameters parameters = {});

		/// @brief Windows are not copyable.
		window(const window&) = delete;

		/// @brief Windows are not copyable.
		window& operator=(const window&) = delete;

		/// @brief Constructs a window by moving the contents of `rhs`.
		/// @param rhs Window to move from.
		/// @invalidation All window views previously associated with `rhs` stay valid, but are now associated with `*this`.
		/// @post `rhs` is left empty after the move.
		[[nodiscard]] window(window&& rhs) noexcept = default;

		/// @brief Replaces the window with one moved from `rhs`.
		/// @param rhs Window to move from.
		/// @invalidation
		/// All window views previously associated with `*this` are invalidated.
		///
		/// All window views previously associated with `rhs` stay valid, but are now associated with `*this`.
		/// @post `rhs` is left empty after the move.
		/// @return Reference to `*this`.
		window& operator=(window&& rhs) noexcept = default;

		/// @brief Closes the window.
		/// @threadsafety This function should only be called on the main thread.
		~window() noexcept = default;

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Sets the title of the window.
		/// @param title New window title string.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the window title failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_title(zstring_view title);

		/// @brief Sets the icon of the window.
		/// @param bitmap Icon bitmap.
		/// @pre The window and `bitmap` must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the window icon failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_icon(const bitmap& bitmap);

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
		/// @param size New size of the window in window units.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the size of the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_size(glm::ivec2 size);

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
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the size of the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_position(glm::ivec2 position);

		/// @brief Sets the window's display mode.
		/// @details
		/// This request may be asynchronous and the new display mode may not have necessarily been applied by the return of this function.
		///
		/// Note that, as this is just a request, this can be denied by the windowing system.
		/// @param display_mode New display mode of the window.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the display mode of the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_display_mode(tr::display_mode display_mode);

		/// @brief Unhides the window.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If showing the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void show();

		/// @brief Hides the window.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If hiding the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void hide();

		/// @brief Raises the window to have input focus.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If raising the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void raise();

		/// @brief Sets the window's vertical synchronisation configuration.
		/// @details `vsync::adaptive` may fall back to `vsync::enabled`.
		/// @param vsync Vertical synchronisation configuration to set.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the vertical synchronisation configuration failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_vsync(vsync vsync);

		/// @brief Enables the sending of text input events in the window.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		void enable_text_input() noexcept;

		/// @brief Disables the sending of text input events in the window.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		void disable_text_input() noexcept;

		/// @brief Sets the mouse mode within the window.
		/// @param mode Mouse mode to set.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If setting the mouse mode failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_mouse_mode(mouse_mode mode);

		/// @brief Swaps the window's front- and backbuffer.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		void flip_backbuffer() noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Checks whether the `tr::window` represents a window.
		/// @return `true` if the `tr::window` represents a window, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept;

		/// @brief Returns the title of the window.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @post The title string view is guaranteed to stay valid until the title is changed or the window is destroyed.
		/// @return Title of the window.
		[[nodiscard]] zstring_view title() const noexcept;

		/// @brief Returns the size of the window in window units.
		/// @details The actual pixel size of the window may differ from the size in window units according to the pixel density of the
		/// window.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If getting the size of the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Size of the window in pixels.
		[[nodiscard]] glm::ivec2 size() const;

		/// @brief Returns the size of the window's backbuffer in pixels.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If getting the size of the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Size of the window's backbuffer in pixels.
		[[nodiscard]] glm::ivec2 backbuffer_size() const;

		/// @brief Returns the window's pixel density factor.
		/// @details This is a ratio of pixel size to window size. For example, if the window is 1920x1080 and it has a high density back
		/// buffer of 3840x2160 pixels, it would have a pixel density of 2.0.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If getting the pixel density of the window failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Pixel density factor of the window.
		[[nodiscard]] float pixel_density() const;

		/// @brief Returns a view to the display the window is on.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @exception window_error If getting the display the window is on failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return View to the display the window is on.
		[[nodiscard]] display_view display() const;

		/// @brief Returns the display mode of the window.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @return Display mode of the window.
		[[nodiscard]] tr::display_mode display_mode() const noexcept;

		/// @brief Checks whether the window is maximized.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @return `true` if the window is maximized, `false` otherwise.
		[[nodiscard]] bool maximized() const noexcept;

		/// @brief Checks whether the window is minimized.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @return `true` if the window is minimized, `false` otherwise.
		[[nodiscard]] bool minimized() const noexcept;

		/// @brief Checks whether the window has input focus.
		/// @pre The window must not be empty.
		/// @threadsafety This function should only be called on the main thread.
		/// @return `true` if the window has input focus, `false` otherwise.
		[[nodiscard]] bool has_focus() const noexcept;

		/// @brief Returns a view to the window.
		/// @pre The window must not be empty.
		/// @return View to the window.
		[[nodiscard]] operator window_view() noexcept;

		/// @}

	  private:
		/// @brief SDL window deleter.
		struct sdl_window_deleter
		{
			/// @brief Destroys an SDL window.
			/// @param window Pointer to the window.
			static void operator()(SDL_Window* window) noexcept;
		};

		//

		/// @brief Managed pointer to an SDL window.
		std::unique_ptr<SDL_Window, sdl_window_deleter> m_window;
	};
} // namespace tr