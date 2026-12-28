/// @file
/// @brief Implements imgui.hpp.

#include <backends/imgui_impl_opengl3.h>
#include <backends/imgui_impl_sdl3.h>
#include <tr/imgui.hpp>
#include <tr/sysgfx/event_view.hpp>
#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/texture_view.hpp>
#include <tr/sysgfx/window_view.hpp>

//

void tr::ImGui::Init(graphics_context& context)
{
	ImGui_ImplSDL3_InitForOpenGL(context.window().sdl_window(), context.sdl_context());
	ImGui_ImplOpenGL3_Init("#version 150");
}

void tr::ImGui::ProcessEvent(event_view event)
{
	ImGui_ImplSDL3_ProcessEvent(&event.sdl_event());
}

void tr::ImGui::Shutdown()
{
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplSDL3_Shutdown();
}

//

ImTextureID tr::ImGui::GetTextureID(texture_view texture) noexcept
{
	return texture.gl_texture();
}

void tr::ImGui::NewFrame()
{
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplSDL3_NewFrame();
}

void tr::ImGui::Draw()
{
	ImGui_ImplOpenGL3_RenderDrawData(::ImGui::GetDrawData());
}