@echo off

REM ============================================================
REM RunWindows.bat
REM
REM Builds and runs the Windows Release application.
REM
REM ============================================================

REM Keep environment changes local to this script.
setlocal

REM Navigate to the directory containing this script.
cd /d "%~dp0"
if errorlevel 1 (
    echo ERROR: Failed to locate project directory.
    exit /b 1
)

REM Build the Windows Release application.
call "%~dp0BuildWindows.bat" Release
if errorlevel 1 (
    echo ERROR: Windows Release build failed.
    exit /b 1
)

REM Launch the compiled executable.
REM Wait for the application to exit before finishing the task.
"Build\Windows\Release\Project003.exe"
if errorlevel 1 (
    echo ERROR: Windows application exited with an error.
    exit /b 1
)

REM Return success to VS Code
exit /b 0
