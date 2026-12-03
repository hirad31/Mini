@echo off
setlocal
cd /d "%~dp0"

where g++ >nul 2>nul
if errorlevel 1 (
  echo Error: g++ was not found.
  echo Install MinGW-w64, for example through MSYS2 UCRT64, and add its bin folder to PATH.
  exit /b 1
)

if not exist build mkdir build

rem Probe C++17 std::filesystem before compiling every Mini source file.
rem GCC 8 may require the separate stdc++fs library, so try both link modes.
> build\filesystem_probe.cpp (
  echo #include ^<filesystem^>
  echo int main^(^) {
  echo     const auto p = std::filesystem::current_path^(^);
  echo     return std::filesystem::exists^(p^) ? 0 : 1;
  echo }
)

set "FILESYSTEM_LIB="
g++ -std=c++17 build\filesystem_probe.cpp -o build\filesystem_probe.exe > build\filesystem_probe.log 2>&1
if errorlevel 1 (
  g++ -std=c++17 build\filesystem_probe.cpp -lstdc++fs -o build\filesystem_probe.exe >> build\filesystem_probe.log 2>&1
  if errorlevel 1 (
    echo.
    echo ERROR: The selected g++ does not provide a working C++17 std::filesystem implementation.
    echo This is a compiler / MinGW toolchain problem, not a Windows 10 or Windows 11 problem.
    echo.
    echo Compiler selected by PATH:
    where g++
    g++ --version
    echo.
    echo Filesystem test output:
    type build\filesystem_probe.log
    echo.
    echo Recommended fix:
    echo   1. Install MSYS2 and open its UCRT64 terminal.
    echo   2. Run: pacman -Syu
    echo   3. Reopen UCRT64 and run: pacman -S --needed mingw-w64-ucrt-x86_64-gcc
    echo   4. In Command Prompt run:
    echo      set PATH=C:\msys64\ucrt64\bin;%%PATH%%
    echo      where g++
    echo      g++ --version
    echo   5. Run build.bat again from the Mini project folder.
    echo.
    echo If MSYS2 is installed in another folder, replace C:\msys64 with that folder.
    exit /b 2
  )
  set "FILESYSTEM_LIB=-lstdc++fs"
)

rem NOMINMAX and WIN32_LEAN_AND_MEAN avoid Windows.h macro/header conflicts.
g++ -std=c++17 -O2 -Wall -Wextra -DNOMINMAX -DWIN32_LEAN_AND_MEAN main.cpp mini\builtins.cpp mini\compiler.cpp mini\editor.cpp mini\errors.cpp mini\filesystem_ops.cpp mini\graphics.cpp mini\input_events.cpp mini\interpreter.cpp mini\lexer.cpp mini\math_extra.cpp mini\plugin_manager.cpp mini\random_extra.cpp mini\repl.cpp mini\utilities.cpp mini\values.cpp %FILESYSTEM_LIB% -o build\mini.exe
if errorlevel 1 exit /b 1

del /q build\filesystem_probe.cpp build\filesystem_probe.log >nul 2>nul
echo Build successful: build\mini.exe
endlocal
