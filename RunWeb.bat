@echo off

REM ============================================================
REM RunWeb.bat
REM
REM Builds and runs the C++ WebAssembly application in Chrome.
REM
REM Usage:
REM     RunWeb.bat Debug
REM     RunWeb.bat Release
REM
REM ============================================================

REM Keep environment variable changes local to this script.
setlocal

REM Read the first command-line argument.
REM %~1 removes surrounding quotation marks.
set "CONFIG=%~1"

REM Normalize Debug/Release to lowercase.
if /I "%CONFIG%"=="Debug" set "CONFIG=debug"
if /I "%CONFIG%"=="Release" set "CONFIG=release"

REM Validate the requested build configuration
if not "%CONFIG%"=="debug" if not "%CONFIG%"=="release" (
    echo ERROR: Invalid build configuration.
    echo Usage: RunWeb.bat Debug^|Release
    exit /b 1
)

REM Change the working directory to this script's directory.
cd /d "%~dp0"
if errorlevel 1 (
    echo ERROR: Failed to locate project directory.
    exit /b 1
)

REM Build the application using BuildWeb.bat.
REM That script initializes Emscripten and invokes CMake.
call "%~dp0BuildWeb.bat" %CONFIG%
if errorlevel 1 (
    echo ERROR: Web build failed.
    exit /b 1
)

REM Initialize Emscripten for this script.
REM BuildWeb.bat uses setlocal, so its environment changes
REM do not persist after it returns.
REM This makes the emrun command available below.
call "C:\Users\vikpa\Documents\Dev\emsdk\emsdk_env.bat"
if errorlevel 1 (
    echo ERROR: Failed to initialize Emscripten.
    exit /b 1
)

REM Launch the compiled application in Chrome.
REM emrun starts a local HTTP server automatically.
REM Port 8081 avoids conflicting with the F5 debug server
REM which uses port 8080.
emrun --browser chrome --port 8081 "Build\Web\%CONFIG%\Project003.html"
if errorlevel 1 (
    echo ERROR: Failed to launch the web application.
    exit /b 1
)

REM Return success to VS Code when emrun exits normally.
exit /b 0
