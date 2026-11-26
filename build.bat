@echo off
setlocal

set BUILD_TYPE=%1
if "%BUILD_TYPE%"=="" set BUILD_TYPE=Release
set SCRIPT_DIR=%~dp0
if "%SCRIPT_DIR:~-1%"=="\" set SCRIPT_DIR=%SCRIPT_DIR:~0,-1%
set TOOLCHAIN_FILE=%SCRIPT_DIR%\vcpkg\scripts\buildsystems\vcpkg.cmake

echo Configuring with CMake...
cmake -S "%SCRIPT_DIR%" -B "%SCRIPT_DIR%\build" -DCMAKE_BUILD_TYPE=%BUILD_TYPE% -DCMAKE_TOOLCHAIN_FILE="%TOOLCHAIN_FILE%"
if errorlevel 1 exit /b 1

echo Building...
cmake --build "%SCRIPT_DIR%\build" --config %BUILD_TYPE%
if errorlevel 1 exit /b 1

echo Done.
