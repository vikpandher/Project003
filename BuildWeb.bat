@echo off

REM ============================================================
REM BuildWeb.bat
REM
REM Builds the C++ project for WebAssembly using Emscripten.
REM
REM Usage:
REM     BuildWeb.bat Debug
REM     BuildWeb.bat Release
REM
REM ============================================================

REM Keep environment variable changes local to this script.
setlocal

REM Read the first command-line argument (%1).
REM %~1 removes surrounding quotation marks.
set "CONFIG=%~1"

REM Normalize Debug/Release to lowercase to match CMake preset names.
if /I "%CONFIG%"=="Debug" set "CONFIG=debug"
if /I "%CONFIG%"=="Release" set "CONFIG=release"

REM Validate the requested build configuration.
if not "%CONFIG%"=="debug" if not "%CONFIG%"=="release" (
    echo ERROR: Invalid build configuration.
    echo Usage: BuildWeb.bat Debug^|Release
    exit /b 1
)

REM Initialize the Emscripten SDK environment.
REM This configures paths for emcc, em++, and SDK dependencies.
REM The environment is automatically configured each time this runs.
call "C:\Users\vikpa\Documents\Dev\emsdk\emsdk_env.bat"
if errorlevel 1 (
    echo ERROR: Failed to initialize Emscripten.
    exit /b 1
)

REM Change the working directory to the directory containing this script.
REM /d also changes the drive if necessary.
REM %~dp0 expands to this batch file's directory.
cd /d "%~dp0"
if errorlevel 1 (
    echo ERROR: Failed to locate project directory.
    exit /b 1
)

REM Configure CMake using the selected preset.
REM Example: cmake --preset web-debug
REM Generates build files in Build/Web/Debug or Build/Web/Release.
cmake --preset web-%CONFIG%
if errorlevel 1 (
    echo ERROR: CMake configuration failed.
    exit /b 1
)

REM Compile and link the project using the generated build files.
REM Example: cmake --build --preset web-debug
cmake --build --preset web-%CONFIG%
if errorlevel 1 (
    echo ERROR: Web build failed.
    exit /b 1
)

REM Build succeeded.
echo.
echo Web %CONFIG% build successful!

REM Return a success code to VS Code.
exit /b 0
