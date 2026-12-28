###########################################################################################################################################
##                                                                                                                                       ##
## Automatically handles tr's dependencies.                                                                                              ##
##                                                                                                                                       ##
## If TR_USE_SYSTEM_LIBRARIES evaluates to true, dependencies are taken from the user's system; otherwise download and build them.       ##
##                                                                                                                                       ##
###########################################################################################################################################

include(FetchContent)
include(CheckIncludeFileCXX)

if(TR_USE_SYSTEM_LIBRARIES)
	message("-- tr: Using system dependencies")
	find_package(PkgConfig REQUIRED)
else()
	message("-- tr: Using fetched dependencies")
endif()

################################################################# UTILITY #################################################################

if(TR_USE_SYSTEM_LIBRARIES)
	find_package(glm REQUIRED)
	pkg_check_modules(lz4 REQUIRED IMPORTED_TARGET liblz4)
	add_library(lz4::lz4 ALIAS PkgConfig::lz4)
else()
	set(LZ4_BUILD_CLI OFF)

	FetchContent_Declare(
		glm
		URL https://github.com/g-truc/glm/releases/download/1.0.3/glm-1.0.3.zip
		DOWNLOAD_EXTRACT_TIMESTAMP true
	)
	FetchContent_Declare(
		lz4
		URL https://github.com/lz4/lz4/archive/refs/tags/v1.12.0.zip
		SOURCE_SUBDIR build/cmake
		DOWNLOAD_EXTRACT_TIMESTAMP true
	)
	FetchContent_MakeAvailable(glm lz4)
	add_library(lz4::lz4 ALIAS lz4_static)
endif()

FetchContent_Declare(
	boost_unordered
	GIT_REPOSITORY https://github.com/MikePopoloski/boost_unordered
	GIT_TAG v1.91.0
	GIT_SHALLOW ON
)
FetchContent_MakeAvailable(boost_unordered)

################################################################## SYSGFX #################################################################

if(TR_BUILD_SYSGFX)
	if(TR_USE_SYSTEM_LIBRARIES)
		find_package(SDL3 REQUIRED)
		find_package(SDL3_ttf REQUIRED)
		find_package(SDL3_image REQUIRED)
	else()
		set(BUILD_SHARED_LIBS OFF)
		option(SDL_STATIC "" ON)
		option(SDL_SHARED "" OFF)
		option(SDL_DISABLE_INSTALL "" ON)
		option(SDL_TEST_LIBRARY "" OFF)
		option(SDL_AUDIO "" OFF)
		option(SDL_HAPTIC "" OFF)
		option(SDL_JOYSTICK "" OFF)
		option(SDL_SENSOR "" OFF)
		option(SDL_CAMERA "" OFF)
		option(SDL_RENDER "" OFF)
		option(SDL_POWER "" OFF)
		option(SDL_HIDAPI "" OFF)
		option(SDL_GPU "" OFF)
		option(SDL_OPENGLES "" OFF)
		option(SDL_VULKAN "" OFF)
		option(SDLTTF_INSTALL "" OFF)
		option(SDLTTF_VENDORED "" ON)
		option(SDLIMAGE_INSTALL "" OFF)
		option(SDLIMAGE_VENDORED "" ON)
		option(SDLIMAGE_AVIF "" OFF)
		option(SDLIMAGE_GIF "" OFF)
		option(SDLIMAGE_JPG "" OFF)
		option(SDLIMAGE_JXL "" OFF)
		option(SDLIMAGE_LBM "" OFF)
		option(SDLIMAGE_PCX "" OFF)
		option(SDLIMAGE_PNM "" OFF)
		option(SDLIMAGE_SVG "" OFF)
		option(SDLIMAGE_TGA "" OFF)
		option(SDLIMAGE_TIF "" OFF)
		option(SDLIMAGE_WEBP "" OFF)
		option(SDLIMAGE_XCF "" OFF)
		option(SDLIMAGE_XPM "" OFF)
		option(SDLIMAGE_XV "" OFF)
		option(SDLIMAGE_PNG "" ON)
		option(SDLIMAGE_QOI "" ON)

		FetchContent_Declare(
			sdl3
			URL https://github.com/libsdl-org/SDL/archive/refs/tags/release-3.4.22.zip
			OVERRIDE_FIND_PACKAGE
			DOWNLOAD_EXTRACT_TIMESTAMP true
		)

		FetchContent_Declare(
			sdl3_ttf
			GIT_REPOSITORY https://github.com/libsdl-org/sdl_ttf.git
			GIT_TAG release-3.2.2
			GIT_SHALLOW true
		)

		FetchContent_Declare(
			sdl3_image
			URL https://github.com/libsdl-org/SDL_image/archive/refs/tags/release-3.4.10.zip
			DOWNLOAD_EXTRACT_TIMESTAMP true
		)

		FetchContent_MakeAvailable(sdl3_ttf sdl3_image sdl3)
	endif()
endif()

################################################################## AUDIO ##################################################################

if(TR_BUILD_AUDIO)
	if(TR_USE_SYSTEM_LIBRARIES)
		find_package(Ogg REQUIRED)
		pkg_check_modules(PC_Vorbis_Vorbis REQUIRED vorbis)
		pkg_check_modules(PC_Vorbis_Enc REQUIRED vorbisenc)
		pkg_check_modules(PC_Vorbis_File REQUIRED vorbisfile)
		find_package(OpenAL REQUIRED)
	else()
		option(ALSOFT_EXAMPLES "" OFF)
		option(ALSOFT_UTILS "" OFF)
		option(ALSOFT_NO_CONFIG_UTIL "" ON)
		option(ALSOFT_INSTALL "" OFF)
		option(ALSOFT_INSTALL_CONFIG "" OFF)
		option(ALSOFT_INSTALL_HRTF_DATA "" OFF)
		option(ALSOFT_INSTALL_AMBDEC_PRESETS "" OFF)
		set(LIBTYPE "STATIC")

		FetchContent_Declare(
			ogg
			URL https://github.com/xiph/ogg/archive/refs/tags/v1.3.6.zip
			DOWNLOAD_EXTRACT_TIMESTAMP true
		)
		FetchContent_MakeAvailable(ogg)
		set(OGG_INCLUDE_DIR ${ogg_SOURCE_DIR}/include)
		set(OGG_LIBRARY ${ogg_SOURCE_DIR})

		FetchContent_Declare(
			vorbis
			URL https://github.com/xiph/vorbis/archive/refs/tags/v1.3.7.zip
			DOWNLOAD_EXTRACT_TIMESTAMP true
		)

		FetchContent_Declare(
			openal-soft
			URL https://github.com/kcat/openal-soft/archive/refs/tags/1.25.2.zip
			DOWNLOAD_EXTRACT_TIMESTAMP true
		)

		FetchContent_MakeAvailable(openal-soft vorbis)
	endif()
endif()

################################################################## IMGUI ##################################################################

if(TR_BUILD_IMGUI)
	FetchContent_Declare(
		imgui
		GIT_REPOSITORY https://github.com/ocornut/imgui.git
		GIT_TAG v1.93.1
	)
	FetchContent_MakeAvailable(imgui)

	add_library(imgui STATIC
		${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
		${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp 
		${imgui_SOURCE_DIR}/imgui.cpp
		${imgui_SOURCE_DIR}/imgui_draw.cpp
		${imgui_SOURCE_DIR}/imgui_tables.cpp
		${imgui_SOURCE_DIR}/imgui_widgets.cpp
		${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp
	)
	target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR})
	target_link_libraries(imgui PRIVATE SDL3::SDL3)
endif()