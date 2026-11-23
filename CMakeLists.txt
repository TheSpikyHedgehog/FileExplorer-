cmake_minimum_required(VERSION 3.21)

project(FileExplorerPlus
    VERSION 0.1.0
    DESCRIPTION "FileExplorer+"
    LANGUAGES CXX
)

# ---------------------------------------------------------------------------
# Global settings
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(FEP_BUILD_TESTS "Build unit tests" ON)
option(FEP_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

# ---------------------------------------------------------------------------
# Shared warning flags
# ---------------------------------------------------------------------------
add_library(fep_warnings INTERFACE)
if(MSVC)
    target_compile_options(fep_warnings INTERFACE /W4 /permissive- /utf-8)
    if(FEP_WARNINGS_AS_ERRORS)
        target_compile_options(fep_warnings INTERFACE /WX)
    endif()
else()
    target_compile_options(fep_warnings INTERFACE
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion
    )
    if(FEP_WARNINGS_AS_ERRORS)
        target_compile_options(fep_warnings INTERFACE -Werror)
    endif()
endif()

# ---------------------------------------------------------------------------
# Core library (all app logic lives here so tests can link it)
# ---------------------------------------------------------------------------
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/include/fep/version.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/fep/version.hpp
    @ONLY
)

add_library(fep_core
    src/core/file_entry.cpp
)
target_include_directories(fep_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)
target_link_libraries(fep_core PRIVATE fep_warnings)

# ---------------------------------------------------------------------------
# Executable
# ---------------------------------------------------------------------------
add_executable(FileExplorerPlus src/main.cpp)
target_link_libraries(FileExplorerPlus PRIVATE fep_core fep_warnings)

# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------
if(FEP_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
