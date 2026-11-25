cmake_minimum_required(VERSION 3.22)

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

option(WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(DEPLOY_QT_ON_BUILD "Copy the Qt DLLs next to the exe after each build" ON)

# ---------------------------------------------------------------------------
# Qt
# ---------------------------------------------------------------------------
# Where Qt is installed. Must match the compiler: this kit is built with
# Qt's own MinGW 13.1 (C:/Qt/Tools/mingw1310_64). Override with
# -DQT_INSTALL_DIR=... if Qt lives somewhere else.
set(QT_INSTALL_DIR "C:/Qt/6.10.3/mingw_64" CACHE PATH "Qt installation for this compiler")
list(APPEND CMAKE_PREFIX_PATH "${QT_INSTALL_DIR}")

find_package(Qt6 6.5 REQUIRED COMPONENTS
    Widgets      # windows, buttons, file tree/list views
    Sql          # SQLite database for file descriptions
    Concurrent   # background work (copying, searching)
    Svg          # SVG icons in themes
)

# Turns on Qt's code generators (moc, uic, rcc) and Qt's recommended defaults.
qt_standard_project_setup()

# ---------------------------------------------------------------------------
# Shared warning flags
# ---------------------------------------------------------------------------
add_library(project_warnings INTERFACE)
if(MSVC)
    target_compile_options(project_warnings INTERFACE /W4 /permissive- /utf-8)
    if(WARNINGS_AS_ERRORS)
        target_compile_options(project_warnings INTERFACE /WX)
    endif()
else()
    target_compile_options(project_warnings INTERFACE
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion
    )
    if(WARNINGS_AS_ERRORS)
        target_compile_options(project_warnings INTERFACE -Werror)
    endif()
endif()

# ---------------------------------------------------------------------------
# Version header: generates version.h from src/version.h.in
# ---------------------------------------------------------------------------
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/src/version.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/version.h
    @ONLY
)

# ---------------------------------------------------------------------------
# Copy the Qt DLLs and plugins next to an exe so it runs straight from the
# IDE or Explorer without editing PATH.
# ---------------------------------------------------------------------------
function(deploy_qt_dlls target)
    if(NOT WIN32 OR NOT DEPLOY_QT_ON_BUILD)
        return()
    endif()
    find_program(WINDEPLOYQT_EXE windeployqt HINTS "${QT_INSTALL_DIR}/bin" REQUIRED)
    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND "${CMAKE_COMMAND}"
                "-DWINDEPLOYQT=${WINDEPLOYQT_EXE}"
                "-DEXE=$<TARGET_FILE:${target}>"
                -P "${PROJECT_SOURCE_DIR}/cmake/DeployQt.cmake"
        COMMENT "Copying Qt DLLs next to ${target}"
    )
endfunction()

# ---------------------------------------------------------------------------
# Executable
# ---------------------------------------------------------------------------
qt_add_executable(FileExplorerPlus
    src/main.cpp
    src/ui/window.cpp
    src/ui/window.h
)
target_include_directories(FileExplorerPlus PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)
target_link_libraries(FileExplorerPlus PRIVATE
    project_warnings
    Qt6::Widgets
    Qt6::Sql
    Qt6::Concurrent
    Qt6::Svg
)

# Debug builds keep a console window (handy for printing); Release builds
# are a normal Windows app with no console.
set_target_properties(FileExplorerPlus PROPERTIES
    WIN32_EXECUTABLE $<NOT:$<CONFIG:Debug>>
)

deploy_qt_dlls(FileExplorerPlus)
