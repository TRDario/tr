###########################################################################################################################################
##                                                                                                                                       ##
## Primary CMake file for tr.                                                                                                            ##
##                                                                                                                                       ##
## tr is divided into several modules.                                                                                                   ##
## The 'utility' module is always included and cannot be disabled.                                                                       ##
## The system and graphics module is enabled by default, but can be disabled by setting TR_BUILD_SYSGFX to OFF. If the system and        ##
## graphics module is enabled, TR_HAS_SYSGFX will be defined as a macro.                                                                 ##
## The audio module is enabled by default, but can be disabled by setting TR_BUILD_AUDIO to OFF. The audio module depends on the sysgfx  ##
## module and will force-enable it if disabled. If the audio module is enabled, TR_HAS_AUDIO will be defined as a macro.                 ##
## The DearImGui module is disabled by default, but can be enabled by setting TR_BUILD_IMGUI to ON. The imgui module depends on the      ##
## sysgfx module and will force-enable it if disabled. If the imgui module is enabled, TR_HAS_IMGUI will be defined as a macro.          ##
##                                                                                                                                       ##
## The default behavior with respect to dependencies is to fetch them via FetchContent. This can be overriden by setting                 ##
## TR_USE_SYSTEM_LIBRARIES to ON, which will try to find all dependencies except Dear ImGui through find_package or pkg_check_modules.   ##
## This is primarily meant to allow for quicker iteration during development.                                                            ##
##                                                                                                                                       ##
## tr uses tr_target_template for compilation specifics, check target_template.cmake for more information.                               ##
##                                                                                                                                       ##
###########################################################################################################################################

cmake_minimum_required(VERSION 3.23.0 FATAL_ERROR)
project(tr LANGUAGES C CXX VERSION 2.0.0)

################################################################# OPTIONS #################################################################

option(TR_BUILD_SYSGFX "Build the system and graphics module." ON)
option(TR_BUILD_AUDIO "Build the audio module." ON)
option(TR_BUILD_IMGUI "Build the Dear ImGui integration module." OFF)
option(TR_BUILD_TESTS "Build tests." OFF)
option(TR_USE_SYSTEM_LIBRARIES "Use system packages for dependencies instead of downloading them." OFF)

if((TR_BUILD_AUDIO OR TR_BUILD_IMGUI) AND NOT TR_BUILD_SYSGFX)
	message("-- tr: Setting 'TR_BUILD_SYSGFX' to 'ON' because another module depends on it.")
	set(TR_BUILD_SYSGFX ON CACHE BOOL "Build the system and graphics module." FORCE)
endif()

################################################################# INCLUDES ################################################################

include(cmake/dependencies.cmake)
include(cmake/defines.cmake)
include(cmake/generate_embeddable.cmake)
include(cmake/generate_unicode_tables.cmake)
include(cmake/target_template.cmake)

#################################################################### TR ###################################################################

add_library(tr INTERFACE)
add_library(tr::tr ALIAS tr)

################################################################# UTILITY #################################################################

add_library(tr_utility STATIC)
add_library(tr::utility ALIAS tr_utility)
tr_impl_target_template(tr_utility)

target_include_directories(tr_utility PUBLIC include)
tr_impl_generate_unicode_case_folding_table(tr_utility PUBLIC data/unicode/CaseFolding.txt case_folding_table.hpp case_folding_table)
target_sources(tr_utility PRIVATE
	src/utility/atlas_packer.cpp
	src/utility/benchmark.cpp
	src/utility/binary_io.cpp
	src/utility/binary_sink.cpp
	src/utility/binary_source.cpp
	src/utility/chrono.cpp
	src/utility/color_hex_code.cpp
	src/utility/encryption.cpp
	src/utility/exception.cpp
	src/utility/iostream.cpp
	src/utility/localization_lexer.cpp
	src/utility/localization_map.cpp
	src/utility/localization_parser.cpp
	src/utility/matrix.cpp
	src/utility/rng.cpp
	src/utility/string_pool.cpp
	src/utility/temporary_file.cpp
	src/utility/timer.cpp
)
target_link_libraries(tr_utility PUBLIC glm::glm lz4::lz4 boost_unordered)
target_link_libraries(tr INTERFACE tr::utility)

################################################################## SYSGFX #################################################################

if(TR_BUILD_SYSGFX)
	add_library(tr_sysgfx STATIC)
	add_library(tr::sysgfx ALIAS tr_sysgfx)
	tr_impl_target_template(tr_sysgfx)

	message("-- tr: Building system and graphics module")
	target_sources(tr_sysgfx PRIVATE
		src/sysgfx/application.cpp
		src/sysgfx/bitmap.cpp
		src/sysgfx/bitmap_view.cpp
		src/sysgfx/clipboard.cpp
		src/sysgfx/cursor.cpp
		src/sysgfx/display.cpp
		src/sysgfx/dynamic_index_buffer.cpp
		src/sysgfx/event_types.cpp
		src/sysgfx/event_view.cpp
		src/sysgfx/exception.cpp
		src/sysgfx/file_dialog.cpp
		src/sysgfx/framebuffer.cpp
		src/sysgfx/graphics_object_id.cpp
		src/sysgfx/graphics_buffer.cpp
		src/sysgfx/graphics_context.cpp
		src/sysgfx/image_unit.cpp
		src/sysgfx/keyboard.cpp
		src/sysgfx/log_sink.cpp
		src/sysgfx/logger.cpp
		src/sysgfx/mapped_untyped_graphics_buffer_span.cpp
		src/sysgfx/message_box.cpp
		src/sysgfx/mutable_texture_view.cpp
		src/sysgfx/opengl.cpp
		src/sysgfx/opengl_debug_callback.cpp
		src/sysgfx/opengl_texture_format.cpp
		src/sysgfx/owning_shader_pipeline.cpp
		src/sysgfx/path.cpp
		src/sysgfx/ping_pong_target.cpp
		src/sysgfx/pixel_format.cpp
		src/sysgfx/pixel_iterator.cpp
		src/sysgfx/pixel_proxy.cpp
		src/sysgfx/render_target.cpp
		src/sysgfx/shader_pipeline.cpp
		src/sysgfx/shader.cpp
		src/sysgfx/static_index_buffer.cpp
		src/sysgfx/sub_bitmap.cpp
		src/sysgfx/texture.cpp
		src/sysgfx/texture_target.cpp
		src/sysgfx/texture_unit.cpp
		src/sysgfx/texture_view.cpp
		src/sysgfx/timer_query.cpp
		src/sysgfx/ttfont.cpp
		src/sysgfx/untyped_dynamic_vertex_buffer.cpp
		src/sysgfx/untyped_shader_buffer.cpp
		src/sysgfx/untyped_static_vertex_buffer.cpp
		src/sysgfx/untyped_uniform_buffer.cpp
		src/sysgfx/vertex_format.cpp
		src/sysgfx/window_view.cpp
		src/sysgfx/window.cpp
	)
	target_compile_definitions(tr_sysgfx PUBLIC TR_HAS_SYSGFX)
	target_link_libraries(tr_sysgfx PUBLIC tr_utility SDL3::SDL3 SDL3_ttf::SDL3_ttf SDL3_image::SDL3_image)
	target_link_libraries(tr INTERFACE tr::sysgfx)
	target_precompile_headers(tr_sysgfx PRIVATE <tr/utility.hpp>)
endif()

################################################################## AUDIO ##################################################################

if(TR_BUILD_AUDIO)
	add_library(tr_audio STATIC)
	add_library(tr::audio ALIAS tr_audio)
	tr_impl_target_template(tr_audio)

	message("-- tr: Building audio module")
	target_sources(tr_audio PRIVATE
		src/audio/audio_buffer.cpp
		src/audio/audio_context.cpp
		src/audio/audio_device_list_view.cpp
		src/audio/audio_device.cpp
		src/audio/audio_source.cpp
		src/audio/audio_stream.cpp
		src/audio/exception.cpp
		src/audio/ogg_audio_stream.cpp
		src/audio/openal.cpp
	)
	target_compile_definitions(tr_audio PUBLIC AL_LIBTYPE_STATIC TR_HAS_AUDIO)
	target_link_libraries(tr_audio PUBLIC tr::utility OpenAL::OpenAL vorbis vorbisenc vorbisfile)
	target_link_libraries(tr INTERFACE tr::audio)
	target_precompile_headers(tr_audio PRIVATE <tr/utility.hpp>)
endif()

################################################################## IMGUI ##################################################################

if(TR_BUILD_IMGUI)
	add_library(tr_imgui STATIC)
	add_library(tr::imgui ALIAS tr_imgui)
	tr_impl_target_template(tr_imgui)

	message("-- tr: Building Dear ImGui module")
	target_sources(tr_imgui PRIVATE src/imgui.cpp)
	target_compile_definitions(tr_imgui PUBLIC AL_LIBTYPE_STATIC TR_HAS_IMGUI)
	target_link_libraries(tr_imgui PUBLIC tr::sysgfx imgui)
	target_link_libraries(tr INTERFACE tr::imgui)
endif()

################################################################## TESTS ##################################################################

if(TR_BUILD_TESTS)
	message("-- tr: Building tests")
	include(CTest)
	add_subdirectory(test)
endif()