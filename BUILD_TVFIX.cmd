@echo off
setlocal
cd /d "%~dp0"
where msbuild >nul 2>&1
if errorlevel 1 (
 echo Open Developer Command Prompt for VS 2022 and run this script.
 exit /b 1
)
msbuild msvc\ReGameDLL.sln /m /t:Build /p:Configuration=Release /p:Platform=Win32 /p:PlatformToolset=v143
if errorlevel 1 exit /b 1
where /r "%CD%" mp.dll
