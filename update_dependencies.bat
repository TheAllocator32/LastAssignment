@echo off
setlocal

cd /d %~dp0

echo Updating vcpkg repository...
git -C vcpkg pull
if errorlevel 1 exit /b 1

echo Checking for package updates...
call vcpkg\vcpkg.exe update
if errorlevel 1 exit /b 1

echo Listing upgradable packages...
call vcpkg\vcpkg.exe upgrade --no-dry-run
if errorlevel 1 exit /b 1
