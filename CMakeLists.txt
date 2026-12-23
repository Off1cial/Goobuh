cmake_minimum_required(VERSION 3.20)

project(engine
  VERSION 0.1
  LANGUAGES C CXX ASM_NASM
)

# ---------------------------------------------------------------------------
# Build configuration
# ---------------------------------------------------------------------------

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(WIN32)
  set(CMAKE_ASM_NASM_OBJECT_FORMAT win64)
else()
  set(CMAKE_ASM_NASM_OBJECT_FORMAT elf64)
endif()

# All generated binaries go into the project's bin/ directory.
set(BIN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/bin")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${BIN_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${BIN_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${BIN_DIR}")

# ---------------------------------------------------------------------------
# Dependencies
# ---------------------------------------------------------------------------

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL3 REQUIRED IMPORTED_TARGET sdl3)

find_package(Vulkan REQUIRED)

# ---------------------------------------------------------------------------
# Shared build configuration
# ---------------------------------------------------------------------------

add_library(build_flags INTERFACE)

target_compile_options(build_flags INTERFACE
  $<$<COMPILE_LANGUAGE:C,CXX>:-Wall;-Wextra;-Wno-missing-field-initializers>
)

if(UNIX AND NOT APPLE)
  target_compile_definitions(build_flags INTERFACE
    LINUX
    _POSIX_C_SOURCE=200809L
    _GNU_SOURCE
  )

  target_link_libraries(build_flags INTERFACE m)

elseif(WIN32)
  target_compile_definitions(build_flags INTERFACE WINDOWS)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  target_compile_options(build_flags INTERFACE
    $<$<COMPILE_LANGUAGE:C,CXX>:-g;-O0;-fno-omit-frame-pointer>
  )

  if(NOT WIN32)
    target_compile_options(build_flags INTERFACE
      -fsanitize=address,undefined
    )

    target_link_options(build_flags INTERFACE
      -fsanitize=address,undefined
    )
  endif()

  add_compile_definitions(_DEBUG)

elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
  target_compile_options(build_flags INTERFACE
    $<$<COMPILE_LANGUAGE:C,CXX>:-O3;-march=native;-flto>
  )

  target_link_options(build_flags INTERFACE -flto)
endif()

target_compile_definitions(build_flags INTERFACE
  RESOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resource/"
)

# ---------------------------------------------------------------------------
# Include directories
# ---------------------------------------------------------------------------

# Third-party headers.
set(SHARED_INCLUDE_DIR
  "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# Project headers.
set(PROJECT_INCLUDE_DIR
  "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

set(ENGINE_INCLUDE_DIR
  "${CMAKE_CURRENT_SOURCE_DIR}/src/engine"
)

set(PUBLIC_INCLUDE_DIR
  "${CMAKE_CURRENT_SOURCE_DIR}/src/engine/public"
)

# ---------------------------------------------------------------------------
# Core shared library
# ---------------------------------------------------------------------------

file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/core/*.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/core/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/core/*.asm"
)

add_library(core SHARED ${CORE_SOURCES})

set_target_properties(core PROPERTIES
  OUTPUT_NAME core
  WINDOWS_EXPORT_ALL_SYMBOLS ON
)

target_include_directories(core
  SYSTEM PUBLIC
    ${SHARED_INCLUDE_DIR}
  PUBLIC
    ${PROJECT_INCLUDE_DIR}
    ${ENGINE_INCLUDE_DIR}
)

target_link_libraries(core PUBLIC
  build_flags
)

# ---------------------------------------------------------------------------
# Engine shared library
# ---------------------------------------------------------------------------

file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/engine/*.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/engine/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/engine/*.asm"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/math/*.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/math/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/math/*.asm"
)

add_library(engine SHARED ${ENGINE_SOURCES})

set_target_properties(engine PROPERTIES
  OUTPUT_NAME engine
  WINDOWS_EXPORT_ALL_SYMBOLS ON
)

target_include_directories(engine
  SYSTEM PUBLIC
    ${SHARED_INCLUDE_DIR}
  PUBLIC
    ${PROJECT_INCLUDE_DIR}
    ${ENGINE_INCLUDE_DIR}
    ${PUBLIC_INCLUDE_DIR}
)

target_compile_definitions(engine PUBLIC
  VULKAN_HPP_DISPATCH_LOADER_DYNAMIC=1
)

target_link_libraries(engine PRIVATE
  build_flags
  core
  PkgConfig::SDL3
  Vulkan::Vulkan
)

if(WIN32)
  target_link_libraries(engine PRIVATE ws2_32)
endif()

# ---------------------------------------------------------------------------
# Game shared library
# ---------------------------------------------------------------------------

file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/game/*.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/game/*.cpp"
)

add_library(game SHARED ${GAME_SOURCES})

set_target_properties(game PROPERTIES
  PREFIX ""
  OUTPUT_NAME game
  WINDOWS_EXPORT_ALL_SYMBOLS ON
)

target_include_directories(game
  SYSTEM PRIVATE
    ${SHARED_INCLUDE_DIR}
  PRIVATE
    ${PROJECT_INCLUDE_DIR}
    ${ENGINE_INCLUDE_DIR}
    ${PUBLIC_INCLUDE_DIR}
)

target_link_libraries(game PRIVATE
  build_flags
)

# ---------------------------------------------------------------------------
# Launcher executable
# ---------------------------------------------------------------------------

add_executable(launcher
  "${CMAKE_CURRENT_SOURCE_DIR}/src/launcher/main.cpp"
)

target_include_directories(launcher
  SYSTEM PRIVATE
    ${SHARED_INCLUDE_DIR}
  PRIVATE
    ${PROJECT_INCLUDE_DIR}
    ${ENGINE_INCLUDE_DIR}
    ${PUBLIC_INCLUDE_DIR}
)

target_link_libraries(launcher PRIVATE
  build_flags
  engine
  core
)

add_dependencies(launcher game)

if(WIN32)
  set_target_properties(launcher PROPERTIES
    WIN32_EXECUTABLE FALSE
  )
endif()

# ---------------------------------------------------------------------------
# Runtime library lookup
# ---------------------------------------------------------------------------

if(UNIX AND NOT APPLE)
  set_target_properties(engine core launcher PROPERTIES
    BUILD_RPATH "$ORIGIN"
    INSTALL_RPATH "$ORIGIN"
  )
endif()
