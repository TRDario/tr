/// @file
/// @brief Provides event types.

#pragma once
#include <tr/sysgfx/keyboard.hpp>
#include <tr/sysgfx/mouse.hpp>
#include <tr/sysgfx/window_view.hpp>
#include <tr/utility/pack_traits.hpp>

namespace tr
{
	class event_view;
}

//

namespace tr
{
	/// @ingroup event
	/// @brief Event emitted when a key is pressed.
	struct key_down_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @brief Whether the event is a repeat.
		bool repeat;

		/// @brief Physical keycode of the pressed key.
		scancode scan;

		/// @brief Virtual keycode of the pressed key.
		keycode key;

		/// @brief Bitmask of held modifiers when the key was pressed.
		keymod mods;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a key down event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit key_down_event(event_view event) noexcept;

		/// @}
	};

	/// @ingroup event
	/// @brief Event emitted when a key is released.
	struct key_up_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @brief Physical keycode of the released key.
		scancode scan;

		/// @brief Virtual keycode of the released key.
		keycode key;

		/// @brief Bitmask of held modifiers when the key was released.
		keymod mods;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a key up event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit key_up_event(event_view event) noexcept;

		/// @}
	};

	/// @ingroup event
	/// @brief Event emitted when text is inputted.
	struct text_input_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @brief View over the inputted text string.
		/// @details This string view is guaranteed to stay valid for the duration of the event callback.
		std::string_view text;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a text input event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit text_input_event(event_view event) noexcept;

		/// @}
	};

	//

	/// @ingroup event
	/// @brief Event emitted when the mouse is moved.
	struct mouse_motion_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @brief Mask of the held mouse buttons.
		mouse_button buttons;

		/// @brief Position of the mouse in window units.
		glm::vec2 position;

		/// @brief Change in mouse position since the last event of this type in window units.
		glm::vec2 delta;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a mouse motion event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit mouse_motion_event(event_view event) noexcept;

		/// @}
	};

	/// @ingroup event
	/// @brief Event emitted when a mouse button is pressed.
	struct mouse_down_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @brief Pressed mouse button.
		mouse_button button;

		/// @brief Number of consecutive clicks.
		u8 clicks;

		/// @brief Position of the mouse in window units.
		glm::vec2 position;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a mouse down event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit mouse_down_event(event_view event) noexcept;

		/// @}
	};

	/// @ingroup event
	/// @brief Event emitted when a mouse button is released.
	struct mouse_up_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @brief Released mouse button.
		mouse_button button;

		/// @brief Position of the mouse in window units.
		glm::vec2 position;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a mouse up event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit mouse_up_event(event_view event) noexcept;

		/// @}
	};

	/// @ingroup event
	/// @brief Event emitted when the mouse wheel is moved.
	struct mouse_wheel_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @brief Change in wheel value.
		glm::vec2 delta;

		/// @brief Position of the mouse in window units.
		glm::vec2 mouse_position;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a mouse wheel event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit mouse_wheel_event(event_view event) noexcept;

		/// @}
	};

	//

	/// @ingroup event
	/// @brief Event emitted when a window is shown.
	struct window_show_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a window showing event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit window_show_event(event_view event) noexcept;

		/// @}
	};

	/// @ingroup event
	/// @brief Event emitted when a window is hidden.
	struct window_hide_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a window hiding event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit window_hide_event(event_view event) noexcept;

		/// @}
	};

	/// @ingroup event
	/// @brief Event emitted when the window backbuffer changes size.
	struct backbuffer_resize_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @brief New size of the backbuffer.
		glm::ivec2 size;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a window backbuffer resizing event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit backbuffer_resize_event(event_view event) noexcept;

		/// @}
	};

	/// @ingroup event
	/// @brief Event emitted when the mouse enters a window.
	struct window_mouse_enter_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a window mouse entering event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit window_mouse_enter_event(event_view event) noexcept;

		/// @}
	};

	/// @ingroup event
	/// @brief Event emitted when the mouse leaves a window.
	struct window_mouse_leave_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a window mouse leaving event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit window_mouse_leave_event(event_view event) noexcept;

		/// @}
	};

	/// @ingroup event
	/// @brief Event emitted when a window gains focus.
	struct window_gain_focus_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a window focus gaining event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit window_gain_focus_event(event_view event) noexcept;

		/// @}
	};

	/// @ingroup event
	/// @brief Event emitted when a window loses focus.
	struct window_lose_focus_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a window focus losing event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit window_lose_focus_event(event_view event) noexcept;

		/// @}
	};

	/// @ingroup event
	/// @brief Event emitted when a window is moved.
	struct window_move_event
	{
		/// @brief View to the window associated with the event.
		window_view window;

		/// @brief New position of the window.
		glm::ivec2 position;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a window movement event from an event view.
		/// @param event Event view to construct from.
		[[nodiscard]] explicit window_move_event(event_view event) noexcept;

		/// @}
	};

	//

	/// @ingroup event
	/// @brief Event emitted for unrecognized event types.
	struct unknown_event
	{
	};

	/// @ingroup event
	/// @brief Event emitted when the application wants to quit.
	struct quit_event
	{
	};

	//

	/// @ingroup event
	/// @brief Concept checking for an event type.
	/// @tparam Target Type to check for being an event type.
	template <typename Target>
	concept event_type =
		one_of<Target, quit_event, window_show_event, window_hide_event, window_move_event, backbuffer_resize_event,
			   window_gain_focus_event, window_lose_focus_event, window_mouse_enter_event, window_mouse_leave_event, key_down_event,
			   key_up_event, text_input_event, mouse_motion_event, mouse_down_event, mouse_up_event, mouse_wheel_event>;
} // namespace tr