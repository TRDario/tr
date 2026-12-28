/// @file
/// @brief Provides SDL main callbacks.

#pragma once
#include <SDL3/SDL.h>
#include <tr/sysgfx/application.hpp>

//

namespace tr::internal
{
	/// @brief Unique pointer to the running application.
	inline std::unique_ptr<application> running_application{};

	/// @brief Global buffer allocated to be freed in case of an out-of-memory error.
	inline std::unique_ptr<char[]> emergency_buffer{new char[16384]};

	//

	/// @brief Shows an "Fatal exception" message box.
	/// @details In case of an out-of-memory error, it frees an emergency buffer to allow for clean-up and logging.
	/// @threadsafety This function should only be called on the main thread.
	/// @param error Error to display.
	void show_fatal_error_message_box(const std::exception& error) noexcept;

	//

	/// @brief Shim around `running_application->initialize()` to make it compatible with SDL.
	/// @param argc, argv Command-line arguments.
	/// @threadsafety This function should only be called on the main thread.
	/// @return SDL app result.
	[[nodiscard]] SDL_AppResult initialize_application(void**, int argc, char** argv);

	/// @brief Shim around `running_application->handle_event()` to make it compatible with SDL.
	/// @param sdl_event SDL event to handle.
	/// @threadsafety This function should only be called on the main thread.
	/// @return SDL app result.
	[[nodiscard]] SDL_AppResult handle_application_event(void*, SDL_Event* sdl_event) noexcept;

	/// @brief Shim around `running_application->update()` to make it compatible with SDL.
	/// @threadsafety This function should only be called on the main thread.
	/// @return SDL app result.
	[[nodiscard]] SDL_AppResult update_application(void*) noexcept;

	/// @brief Shim around `running_application->shut_down()` to make it compatible with SDL.
	void shut_down_application(void*, SDL_AppResult) noexcept;

	/// @brief Shim around `SDL_EnterAppMainCallbacks()` to call it through `SDL_RunApp`.
	/// @param argc, argv Command-line arguments.
	/// @return Exit code of the application.
	[[nodiscard]] int run_application_main_loop(int argc, char** argv) noexcept;
} // namespace tr::internal