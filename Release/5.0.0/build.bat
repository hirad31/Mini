@echo off
setlocal
cd /d "%~dp0"
where g++ >nul 2>nul
if errorlevel 1 (
  echo Error: g++ was not found.
  echo Install MinGW-w64, for example through MSYS2, and add its bin folder to PATH.
  exit /b 1
)
if not exist build mkdir build
g++ -std=c++17 -O2 -Wall -Wextra main.cpp mini\builtins.cpp mini\compiler.cpp mini\editor.cpp mini\errors.cpp mini\filesystem_ops.cpp mini\graphics.cpp mini\input_events.cpp mini\interpreter.cpp mini\lexer.cpp mini\math_extra.cpp mini\plugin_manager.cpp mini\random_extra.cpp mini\repl.cpp mini\utilities.cpp mini\values.cpp -o build\mini.exe
if errorlevel 1 exit /b 1
echo Build successful: build\mini.exe
endlocal
