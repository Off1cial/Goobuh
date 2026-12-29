
cmake_minimum_required(VERSION 3.20)

project(engine VERSION 0.1 LANGUAGES C CXX ASM_NASM)

# Config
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

# Directories
set(BIN_DIR "${PROJECT_SOURCE_DIR}/bin")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${BIN_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${BIN_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${BIN_DIR}")

# Dependencies
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL3 REQUIRED IMPORTED_TARGET sdl3)
find_package(Vulkan REQUIRED)

# General build flags
add_library(BUILDFLAGS INTERFACE)

target_compile_options(BUILDFLAGS INTERFACE
  $<$<COMPILE_LANGUAGE:C,CXX>:-Wall;-Wextra;-Wno-missing-field-initializers>
)

if(UNIX AND NOT APPLE)
  target_compile_definitions(BUILDFLAGS INTERFACE
    LINUX
    _POSIX_C_SOURCE=200809L
    _GNU_SOURCE
  )

  target_link_libraries(BUILDFLAGS INTERFACE m)

elseif(WIN32)
  target_compile_definitions(BUILDFLAGS INTERFACE WINDOWS)
endif()

# Debug/Release modifications
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  target_compile_options(BUILDFLAGS INTERFACE
    $<$<COMPILE_LANGUAGE:C,CXX>:-g;-O0;-fno-omit-frame-pointer>
  )

  target_compile_definitions(BUILDFLAGS INTERFACE _DEBUG)

  if(NOT WIN32)
    target_compile_options(BUILDFLAGS INTERFACE
      -fsanitize=address,undefined
    )

    target_link_options(BUILDFLAGS INTERFACE
      -fsanitize=address,undefined
    )
  endif()

elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
  target_compile_options(BUILDFLAGS INTERFACE
    $<$<COMPILE_LANGUAGE:C,CXX>:-O3;-march=native;-flto>
  )

  target_link_options(BUILDFLAGS INTERFACE -flto)
endif()

target_compile_definitions(BUILDFLAGS INTERFACE
  RESOURCE_DIR="${PROJECT_SOURCE_DIR}/resource/"
  BIN_DIR="${PROJECT_SOURCE_DIR}/bin/"
)

# Build directories
set(SRC_DIR "${PROJECT_SOURCE_DIR}/src")
set(THIRD_PARTY "${PROJECT_SOURCE_DIR}/include")
set(PUBLIC_DIR "${SRC_DIR}/public")

# Shared sources, compiled into each module
file(GLOB_RECURSE SRC_SHARED CONFIGURE_DEPENDS
  "${SRC_DIR}/shared/*.c"
  "${SRC_DIR}/shared/*.cpp"
  "${SRC_DIR}/shared/*.asm"
)

# General module function
function(module_sources OUTPUT MODULE)
  file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${SRC_DIR}/${MODULE}/*.c"
    "${SRC_DIR}/${MODULE}/*.cpp"
    "${SRC_DIR}/${MODULE}/*.asm"
  )

  set(${OUTPUT} ${SOURCES} PARENT_SCOPE)
endfunction()

# Common include directories
function(module_includes TARGET)
  # third-party: warnings hidden
  target_include_directories(${TARGET} SYSTEM PUBLIC "${THIRD_PARTY}")

  # your code: warnings shown
  target_include_directories(${TARGET}
    PUBLIC "${SRC_DIR}" "${PUBLIC_DIR}"
    PRIVATE "${SRC_DIR}/${TARGET}"
  )

  target_link_libraries(${TARGET} PRIVATE BUILDFLAGS)
endfunction()


# Math - static
module_sources(SRC_MATH math)

add_library(math STATIC
  ${SRC_MATH}
  ${SRC_SHARED}
)

module_includes(math)

# Core - dynamic
module_sources(SRC_CORE core)

add_library(core SHARED
  ${SRC_CORE}
  ${SRC_SHARED}
)

module_includes(core)

# Engine - dynamic
module_sources(SRC_ENGINE engine)

add_library(engine SHARED
  ${SRC_ENGINE}
  ${SRC_SHARED}
)

module_includes(engine)

target_link_libraries(engine PRIVATE
  core
  math
  PkgConfig::SDL3
  Vulkan::Vulkan
)

if(WIN32)
  target_link_libraries(engine PRIVATE ws2_32)
endif()

# Client - dynamic
module_sources(SRC_CLIENT client)

add_library(client SHARED
  ${SRC_CLIENT}
  ${SRC_SHARED}
)

module_includes(client)

target_link_libraries(client PRIVATE
  engine
  core
  math
)

# Game - dynamic
module_sources(SRC_GAME game)

add_library(game SHARED
  ${SRC_GAME}
  ${SRC_SHARED}
)

module_includes(game)

target_link_libraries(game PRIVATE
  engine
  core
  math
)

# Server - dynamic
module_sources(SRC_SERVER server)

add_library(server SHARED
  ${SRC_SERVER}
  ${SRC_SHARED}
)

module_includes(server)

target_link_libraries(server PRIVATE
  engine
  core
  math
)

# Physics - dynamic
module_sources(SRC_PHYSICS physics)
add_library(physics SHARED
    ${SRC_PHYSICS}
    ${SRC_SHARED}
)
module_includes(physics)
target_link_libraries(physics PRIVATE
   core
   math
)

# Launcher - executable
module_sources(SRC_LAUNCHER launcher)

add_executable(launcher
  ${SRC_LAUNCHER}
  ${SRC_SHARED}
)

module_includes(launcher)

target_link_libraries(launcher PRIVATE
  engine
  core
  math
)

if(WIN32)
  target_link_libraries(launcher PRIVATE ws2_32)

  foreach(MODULE core engine client game server)
    set_target_properties(${MODULE} PROPERTIES
      WINDOWS_EXPORT_ALL_SYMBOLS ON
    )
  endforeach()
endif()

# Runtime library lookup
if(UNIX AND NOT APPLE)
  set_target_properties(core engine client game server physics launcher PROPERTIES
    BUILD_RPATH "$ORIGIN"
    INSTALL_RPATH "$ORIGIN"
  )
endif()
