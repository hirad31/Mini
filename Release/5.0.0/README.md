# Mini Language 5.0.0

Mini is a small, command-oriented programming language with variables, expressions, functions, arrays, dictionaries, control-flow blocks, console input/output, file operations and an interactive REPL. Version 5.0.0 improves nested control flow and input waiting, repairs inline colors in `println`, and adds a native C++ plugin workflow.

## Build

When `mini` starts without a source-file argument, it clears the interactive terminal (including scrollback on terminals that support it) before showing the REPL. Running a script, `--help`, or `--version` does not clear the terminal. Typing `dev` clears it again; developer mode uses green text and preserves the terminal's own background.

The project requires a C++17 compiler. The `devc`/`devp` plugin builders specifically invoke `g++` (or the executable named by `CXX`). You do not need a separate product called “C++”: `g++` is the compiler that compiles C++ source code.

### Linux (Ubuntu / Linux Mint / Debian)

```bash
sudo apt update
sudo apt install g++
chmod +x build.sh
./build.sh
./build/mini --version
```

Run a program:

```bash
./build/mini examples/plugins/use_plugin.mini
```

The executable is created at `build/mini`. Its plugin directory is `build/plugins/`.

### macOS

Install Apple's command-line developer tools (they provide the `g++` command, which is normally backed by Apple Clang):

```bash
xcode-select --install
chmod +x build.sh
./build.sh
./build/mini --version
```

For plugin compilation, make sure `g++ --version` works in Terminal. Set `CXX` if your compiler has a different command name:

```bash
CXX=g++ ./build.sh
```

### Windows

Install MinGW-w64 (for example through MSYS2), add its `bin` directory to `PATH`, and verify `g++ --version` works in Command Prompt. Then run:

```bat
build.bat
build\mini.exe --version
```

The build script creates `build\mini.exe`. Windows plugins are DLL-compatible native libraries with the `.miniplugin` suffix. A Windows DLL cannot be loaded by native Linux/macOS Mini, and a Linux/macOS plugin cannot be loaded by Windows Mini. For Linux/macOS plugins, use that operating system's native compiler and libraries. Wine is optional: when you specifically need a Windows DLL, Wine can run some Windows compiler/build tools or a Windows build of Mini; the Windows-targeting compiler creates the DLL. Wine itself is not a compiler and does not convert a DLL into a Linux/macOS library. Mini chooses linker flags for the OS it was built on, so native Linux/macOS `devc` produces a native plugin; use Windows Mini with a Windows-targeted MinGW-w64 toolchain (on Windows or in a configured Wine environment) for a Windows DLL.

### CMake (all supported desktop platforms)

```bash
cmake -S . -B build-cmake
cmake --build build-cmake --config Release
```

CMake builds the Mini executable. To use `devc` or `devp`, also install a `g++` command and put it on `PATH`.

## Run Mini

```bash
mini program.mini
mini
mini --help
mini --version
mini --nocolor program.mini
mini --compile program.mini program.exe
```

`--compile` is Mini's existing standalone-program packager. `devc` and `devp` compile native C++ plugins. `devc` accepts a plugin name and searches conventional source locations; `devp` accepts an explicit source path.

## Control-flow and input fixes

The block matcher now recognizes nested blocks and both common styles:

```mini
x = 5
while x < 10
    if (x == 7)
        println "seven"
    else
        println x
    endif
    x += 1
endwhile
```

Parenthesized control-flow headers such as `while (x < 10)` and `if (x == 7)` are supported as well. Brace-delimited `if` branches and function bodies are also matched, including nested braces. `stop` is now respected by active loops. `wait key a`, `wait keyboard a`, and the common misspelling `wait keybord a` wait for the requested key; `wait` is a normal blocking operation and can be placed inside `while`, `if`, functions and other blocks.

Inline color tags are rendered consistently by both `print` and `println`. The terminal color is reset after a colored string even if the closing `{:end:}` tag is omitted:

```mini
println "{:light_green:}Ready{:end:}"
println("{:red:}Warning text{:end:} - normal text")
```

## Developer console

Start the REPL and type:

```text
dev
```

This enters the restricted Mini developer console. The console keeps the terminal’s own background and uses green hacker-style foreground text; Mini clears the screen when entering developer mode. In this mode, `help`, `devc`, `devp`, `cd`, `pwd`, `normal` (also `main` or `exitdev`) and `exit` are available; regular Mini statements such as `print`, `if` and `while` are not run there. `devc` and `devp` are rejected in the normal console and work only after entering `dev`. `help` explains the plugin format and API.

The normal prompt shows only the working directory as `<path>` (no `MINI` label). The developer prompt shows `MINI-DEV (path) >`. Both update immediately after `cd`. `devc` and `devp` are blocked in the normal console and can only be used after `dev`.

To return from developer mode without closing Mini, enter:

```text
normal
```

`main` and `exitdev` are aliases. `exit` still quits Mini completely.

Inside the Mini developer console, compile by plugin name:

```text
devc :;: plugin_name :;:
```

`devc` searches the current directory, `plugins/`, `examples/plugins/`, the executable directory, and the published source folder for `plugin_name.mini`. It writes `plugins/plugin_name.miniplugin` next to the Mini executable, which is exactly where `add` looks for the binary. Use `cd path` and `pwd` in developer mode to change or inspect the search directory. The normal prompt displays only `<path>`; the developer prompt displays `MINI-DEV (path) >`. Type `normal` to return to the normal Mini console without quitting the program; `exit` still quits Mini.

For an explicit source path, use `devp` in the developer console or from a normal terminal:

```text
devp :;: path/to/plugin.mini :;:
```

```bash
mini devp path/to/plugin.mini
```

## Native plugin format

Plugins use `.mini` as their package/source extension, but the code inside the `!cpp!` section is real C++, not Mini syntax. The plugin file uses this structure:

```text
+/mini-dev\+
*$open$*
0gcc0
g++ :;: -Wall -Wextra :;:
add :;: hello :;:
!cpp!
:;:
#include <string>
#include "helper.h"

static MiniPluginAPI* miniApi = nullptr;
static void hello_command(const char* arguments) {
    const std::string text = arguments ? arguments : "";
    miniApi->println((std::string("Hello ") + text).c_str());
}

extern "C" MINI_PLUGIN_EXPORT void mini_plugin_init(MiniPluginAPI* api) {
    miniApi = api;
    api->register_command("hello", hello_command);
}
:;:
?cpp?
-/mini+dev\-
```

The lines mean:

- `+/mini-dev\+` and `-/mini+dev\-` mark the plugin document.
- `*$open$*` is optional. When present, the original `.mini` file and any nearby `.minih` headers are copied to `plugins/source/<plugin-name>/` after a successful build.
- `0gcc0` marks the g++ build section. Mini uses the system `g++` command; the following `g++ :;: ... :;:` line adds compiler flags.
- `add :;: hello :;:` chooses the output name. Without it, the input filename is used.
- `!cpp!`, `?cpp?` and the surrounding `:;:` lines enclose the real C++ source code.

### Header files (`.minih`)

Keep header files next to the plugin source. A header such as `helper.minih` uses the same outer markers and C++ section:

```text
+/mini-dev\+
!cpp!
:;:
#pragma once
inline const char* helper_message() { return "from helper"; }
:;:
?cpp?
-/mini+dev\-
```

In the C++ source, include it by its normal C++ header name:

```cpp
#include "helper.h"
```

During `devc` or `devp`, Mini stages `helper.minih` as `helper.h` for g++. Normal system headers such as `<string>` and `<vector>` are included normally.

### Loading and using a plugin

A successful build creates:

```text
<folder containing mini executable>/
  mini (or mini.exe)
  plugins/
    hello.miniplugin
```

Load a plugin in a regular Mini program with:

```mini
add :;: hello :;:
hello "Mini user"
```

The plugin exports `mini_plugin_init(MiniPluginAPI*)` and registers one or more commands. The ABI is defined in `mini/plugin_api.h` and is also supplied automatically in the temporary plugin build folder. API version 1 provides:

- `register_command(name, callback)`
- `print(text)` and `println(text)`
- `get_number(name)` / `set_number(name, value)`
- `get_string(name)` / `set_string(name, value)`
- `report_error(message)`

A plugin callback receives the raw argument text after its command name. Parse those arguments in C++ as needed.

### Binary and security note

`.miniplugin` is a native shared-library binary (DLL-compatible on Windows, a shared object on Linux, and a dynamic library on macOS), stored with the same suffix on each platform. The build uses optimization and symbol stripping and does not package the original C++ source unless `*$open$*` is present.

For a cross-platform plugin, put platform-specific `#include` directives and implementations in the `.mini` file's `!cpp!` section, using C++ preprocessor guards such as `#if defined(_WIN32)`, `#elif defined(__APPLE__)`, and `#elif defined(__linux__)`. Put reusable custom headers in companion `.minih` files and include them with their ordinary C++ name, such as `#include "helper.h"`. Use the native APIs and libraries of the target OS. Wine is only an optional compatibility layer for running some Windows tools or Windows Mini; it does not itself compile DLLs or convert them into native Linux/macOS libraries.

**A native binary cannot be guaranteed to be encrypted or impossible to reverse-engineer.** Disassembly and reverse engineering are always possible to some degree. The plugin format protects casual source browsing by distributing compiled code, but it is not cryptographic source protection. Also, a native plugin executes with the same operating-system permissions as Mini. Only load plugins from developers you trust.

## Examples and tests

- `examples/plugins/greet.mini` — sample native plugin
- `examples/plugins/message.minih` — helper C++ header packaged as `.minih`
- `examples/plugins/use_plugin.mini` — loads and calls the example plugin
- `tests/control_flow.mini` — nested loop / conditional smoke test
- `tests/colors.mini` — inline color test
- `tests/brace_blocks.mini` — brace-delimited if/function test
- `tests/wait_inside_loop.mini` — interactive keyboard wait test (press A twice)
- `tests/dev_console_test.sh` — verifies dev-only commands, normal-mode return, and both path-aware prompts

Compile and run the sample plugin from the project directory after building Mini:

```text
./build/mini
> dev
MINI-DEV (project/examples/plugins) > devc :;: greet :;:
MINI-DEV (project/examples/plugins) > normal
<project/examples/plugins>
```

Then return to the project root and run:

```bash
./build/mini examples/plugins/use_plugin.mini
```

Run the console and interpreter regression tests with:

```bash
./tests/dev_console_test.sh
./tests/run_smoke_tests.sh
./tests/plugin_devc_test.sh
```

You can also use the explicit-path shortcut `./build/mini devp examples/plugins/greet.mini`.

## Version 5.0.0 changes

- Fixed nested block matching, parenthesized `if` / `while` headers and brace-delimited function/control-flow bodies.
- Fixed `while` loops continuing after `stop` and made loop exit behavior consistent.
- Made `wait key` blocking and usable from nested blocks; added `keyboard` and `keybord` aliases.
- Added nonblocking terminal key polling on POSIX systems.
- Fixed function-style command parsing when quoted arguments contain spaces, including `println("...")`.
- Ensured inline color output from `println` resets the terminal color safely.
- The interactive REPL clears the terminal before its first prompt. Entering `dev` clears it again; developer mode uses green foreground text and preserves the terminal's own background.
- Changed newly compiled plugin binaries from `.minicpp` to `.miniplugin`; `add` still accepts legacy `.minicpp` binaries. Expanded built-in `help`, developer-console `help`, and `help.txt` with complete plugin and `.minih` examples.
- Added `devc :;: name :;:` name-based plugin compilation that writes to the exact directory used by `add`; retained explicit-path `devp`, `.miniplugin` native plugin loading, the C plugin ABI and `.minih` header staging. The loader also accepts older `.minicpp` binaries for compatibility.
- Restricted the interactive `devc` and `devp` commands to developer mode, added `normal` (aliases: `main`, `exitdev`) to return to the normal console without quitting, and added live working-directory indicators to both prompts.
- Fixed `cd` argument handling for quoted and unquoted paths containing spaces; bare `cd` returns to the home directory.
- Added Linux/macOS build script, Windows build script, and CMake configuration.
