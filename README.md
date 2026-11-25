# FileExplorer+

A C++20 file explorer. The current skeleton is a command-line program that lists a directory's contents.

See [docs/PLAN.md](docs/PLAN.md) for the step-by-step build plan.

## Ideas and Future Goals
- Customized themes & theme "packs" (files)
- Add description to different files
- Able to change icons for different files (use windows defaults if user doesn't have custom icon)

## Layout

```
CMakeLists.txt        Root build script
CMakePresets.json     Configure/build presets (Qt MinGW x64)
cmake/                Helper CMake scripts (Qt DLL deployment)
docs/PLAN.md          Step-by-step build plan
src/main.cpp          Program entry point
src/version.h.in      Version number template (CMake generates version.h from it)
src/ui/               Windows and widgets
```

## Requirements

- CMake 3.22 or newer
- Qt 6.10.3 for MinGW 64-bit, in `C:\Qt\6.10.3\mingw_64`
- Qt's MinGW 13.1 compiler, in `C:\Qt\Tools\mingw1310_64` (Qt must be used with the compiler it was built with)

Both can be installed without a Qt account using [aqtinstall](https://github.com/miurahr/aqtinstall):

```powershell
python -m pip install aqtinstall
python -m aqt install-qt windows desktop 6.10.3 win64_mingw -O C:\Qt
python -m aqt install-tool windows desktop tools_mingw1310 qt.tools.win64_mingw1310 -O C:\Qt
```

If Qt is somewhere else, pass `-DQT_INSTALL_DIR=<path to mingw_64>` to CMake.

## Build and run

```powershell
cmake --preset mingw-debug
cmake --build --preset mingw-debug
.\build\mingw-debug\FileExplorerPlus.exe
```

After each build, the Qt DLLs are copied next to the exe, so it runs without changing PATH.

In CLion: add a MinGW toolchain pointing at `C:\Qt\Tools\mingw1310_64`, and use it in the CMake profile.

## Build options

| Option               | Default | Meaning                          |
|----------------------|---------|----------------------------------|
| `WARNINGS_AS_ERRORS` | `OFF`   | Treat compiler warnings as errors |
| `DEPLOY_QT_ON_BUILD` | `ON`    | Copy Qt DLLs next to the exe after each build |
| `QT_INSTALL_DIR`     | `C:/Qt/6.10.3/mingw_64` | Qt installation to build against |
