cmake_minimum_required(VERSION 3.28.3)

project(acidwarp-switch LANGUAGES C CXX)

# This line doesn't actually work in my experience.
set(CMAKE_TOOLCHAIN_FILE "${DEVKITPRO}/cmake/Switch.cmake" CACHE PATH "toolchain file")

add_compile_definitions(__SWITCH__)
add_compile_definitions(SDL_PLATFORM_SWITCH)
add_compile_definitions(SDL_VIDEO_DRIVER_SWITCH)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Force SDL3_image to use static WebP libraries
#set(SDLIMAGE_WEBP ON CACHE BOOL "Enable WebP support" FORCE)
set(SDLIMAGE_WEBP_SHARED OFF CACHE BOOL "Use shared WebP library" FORCE)
set(SDLIMAGE_DEPS_SHARED OFF CACHE BOOL "Use shared dependency libraries" FORCE)

include(CheckCXXSourceCompiles)
include(CMakeDependentOption)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}" CACHE PATH "Directory where to put executables")

include(FetchContent)

FetchContent_Declare(
	SDL3
	GIT_REPOSITORY "https://github.com/SnepOMatic/SDL3-Switch.git"
	GIT_TAG "switch-sdl-3.2.14"
	EXCLUDE_FROM_ALL
)
set(CMAKE_DISABLE_PRECOMPILE_HEADERS ON CACHE BOOL "Disable PCH globally" FORCE)
FetchContent_MakeAvailable(SDL3)

FetchContent_Declare(
	SDL3_image
	GIT_REPOSITORY "https://github.com/libsdl-org/SDL_image.git"
	GIT_TAG "release-3.2.x"
	EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(SDL3_image)

# Add the acidwarp source directory
add_subdirectory(acidwarp)

# Create an executable that links to the main library
add_executable(acidwarp-switch acidwarp.cpp)


find_library(OPENGL_ES2_LIBRARY NAMES GLESv2 PATHS ${DEVKITPRO}/portlibs/switch/lib)

if(OPENGL_ES2_LIBRARY)
    message(STATUS "Found OpenGL: enabling OpenGL ES 2.x renderer")
    target_link_libraries(acidwarp-switch PRIVATE ${OPENGL_ES2_LIBRARY})
else()
    message(STATUS "🧩 OpenGL ES 2.x support not enabled")
endif()


target_link_libraries(acidwarp-switch PRIVATE main SDL3::SDL3 SDL3_image::SDL3_image m)

target_include_directories(main PRIVATE ${DEVKITPRO}/portlibs/switch/include)
target_link_libraries(main PRIVATE SDL3::SDL3 SDL3_image::SDL3_image GLESv2)

# Install targets
install(TARGETS acidwarp-switch DESTINATION bin)

find_program(NACPTOOL NAMES nacptool)
  find_program(ELF2NRO NAMES elf2nro)
  
  add_custom_command(
      OUTPUT "acidwarp-switch.nacp"
      COMMAND "${NACPTOOL}"
        --create
        "acidwarp"
        "SnepOMatic"
        "${CMAKE_PROJECT_VERSION_MAJOR}.${CMAKE_PROJECT_VERSION_MINOR}.0"
        "acidwarp-switch.nacp"
      VERBATIM
  )

  add_custom_command(
      OUTPUT "acidwarp-switch.nro"
      COMMAND "${ELF2NRO}"
        "$<TARGET_FILE:acidwarp-switch>"
        "$<TARGET_FILE_DIR:acidwarp-switch>/acidwarp-switch.nro"
        "--icon=${CMAKE_SOURCE_DIR}/icon.jpg"
        "--nacp=${CMAKE_BINARY_DIR}/acidwarp-switch.nacp"
      DEPENDS "${CMAKE_SOURCE_DIR}/icon.jpg" "${CMAKE_BINARY_DIR}/acidwarp-switch.nacp"
      VERBATIM
  )

  add_custom_target(switch-nro
    ALL
    DEPENDS "${CMAKE_BINARY_DIR}/acidwarp-switch.nro"
    COMMENT "Build switch NRO from ELF"
  )