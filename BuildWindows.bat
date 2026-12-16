@echo off

REM ============================================================
REM BuildWindows.bat
REM
REM Builds the C++ project for Windows using MSVC.
REM
REM Usage:
REM     BuildWindows.bat Debug
REM     BuildWindows.bat Release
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
    echo Usage: BuildWindows.bat Debug^|Release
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
REM Example: cmake --preset windows-debug
REM Uses the Visual Studio generator to configure the project.
REM Debug and Release share the Build/Windows directory.
cmake --preset windows-%CONFIG%
if errorlevel 1 (
    echo ERROR: CMake configuration failed.
    exit /b 1
)

REM Compile and link the project using MSVC.
REM Example: cmake --build --preset windows-debug
REM The build preset selects Debug or Release.
cmake --build --preset windows-%CONFIG%
if errorlevel 1 (
    echo ERROR: Windows build failed.
    exit /b 1
)

REM Build succeeded.
echo.
echo Windows %CONFIG% build successful!

REM Return a success code to VS Code.
exit /b 0
