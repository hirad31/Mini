# Prompt for an AI: Create a Mini 5.0.0 native C++ plugin

You are writing a **native C++ plugin for Mini Language 5.0.0**. Read this entire prompt and follow the file format exactly. The plugin source package is a text file ending in `.mini`; it is not an ordinary Mini program. The code inside its `!cpp!` section is real C++ and must use C++ syntax, C++ comments (`//` or `/* */`), and normal C++ headers. Do not write Mini-language comments or Mini commands inside the C++ region.

## 1. What Mini is

Mini is an interpreted, English-like language. Its normal programs use statements such as:

```mini
x = 5
println "Hello"
if x > 2
    println "large"
endif
while x < 10
    x += 1
endwhile
```

Mini supports variables, strings, numbers, booleans, arrays, dictionaries, functions, conditions, loops, console input/output, file utilities and built-in commands. Mini 5.0.0 can load native plugins by name. A normal Mini program loads a plugin with:

```mini
add :;: plugin_name :;:
```

The plugin file is compiled with the system `g++` command via Mini's `devc` command (or `devp` when providing an explicit file path). In the interactive Mini REPL, enter `dev` before using `devc` or `devp`; both commands are restricted to developer mode. Use `normal` (aliases: `main` or `exitdev`) to return to the regular Mini console without quitting. The regular prompt displays only `<current-path>` (there is no `MINI` label); the developer prompt displays `MINI-DEV (current-path) >`. The produced native library is stored as `plugins/plugin_name.miniplugin` next to the Mini executable.

## 2. Required plugin package structure

Every plugin source file must be a `.mini` file with this exact outer structure:

```text
+/mini-dev\+
[optional metadata]
!cpp!
:;:
// Real C++ code goes here.
:;:
?cpp?
-/mini+dev\-
```

The first non-whitespace line must be `+/mini-dev\+`. The final non-whitespace line must be `-/mini+dev\-`. The file must contain one `!cpp!` opener and one `?cpp?` closer in that order. Put a standalone `:;:` line immediately after `!cpp!` and another standalone `:;:` immediately before `?cpp?`. Those two lines delimit the C++ source region for humans and are removed by the plugin builder.

Valid optional metadata (place before `!cpp!`):

```text
*$open$*
0gcc0
g++ :;: -Wall -Wextra :;:
add :;: plugin_name :;:
```

- `*$open$*` is optional. When present, Mini preserves the `.mini` source and all nearby `.minih` header sources under `plugins/source/plugin_name/` after a successful build.
- `0gcc0` marks the g++ build configuration section.
- `g++ :;: flags :;:` is optional. Add valid g++ flags between the two `:;:` markers, for example `-Wall -Wextra`. Do not replace the required shared-library flags supplied by Mini.
- `add :;: plugin_name :;:` is optional. It selects the output basename. Use only letters, numbers, `_` and `-`. Do not add `.miniplugin` to this name.
- When the `add` metadata line is omitted, the source filename without `.mini` is the plugin name.

The build system adds `plugin_api.h` automatically to the include path. You can write `#include "plugin_api.h"` explicitly if you want to make the dependency clear.

## 3. C++ plugin ABI — required export

The plugin must export this exact function:

```cpp
extern "C" MINI_PLUGIN_EXPORT void mini_plugin_init(MiniPluginAPI* api)
```

Mini calls it once when the plugin is loaded. The plugin must use the supplied API pointer to register its commands. Do not try to call private Mini C++ functions or link against Mini's internal C++ objects.

The ABI structure is defined in `mini/plugin_api.h` and version 1 contains:

```cpp
typedef void (*MiniPluginCommand)(const char* arguments);

typedef struct MiniPluginAPI {
    uint32_t abi_version;
    void (*register_command)(const char* command_name, MiniPluginCommand callback);
    void (*print)(const char* text);
    void (*println)(const char* text);
    double (*get_number)(const char* variable_name);
    void (*set_number)(const char* variable_name, double value);
    const char* (*get_string)(const char* variable_name);
    void (*set_string)(const char* variable_name, const char* value);
    void (*report_error)(const char* message);
} MiniPluginAPI;
```

The callback receives the raw text after the command name. For example, for this Mini line:

```mini
window "My title" 800 600
```

The callback registered for `window` receives the raw argument string similar to `"My title" 800 600`. Parse it in C++ with correct quote handling. The callback type must be:

```cpp
static void window_command(const char* arguments) {
    // Implement the plugin command in C++.
}
```

Register it during initialization:

```cpp
extern "C" MINI_PLUGIN_EXPORT void mini_plugin_init(MiniPluginAPI* api) {
    api->register_command("window", window_command);
}
```

Store the `MiniPluginAPI*` in a static/global pointer only when necessary for commands to call API functions later. Mini keeps loaded libraries open while the process is running, so registered callbacks remain resident. Avoid throwing C++ exceptions across the plugin ABI boundary; catch exceptions inside the callback and report them with `api->report_error`.

## 4. Header files: `.minih`

Any plugin may use zero or more `.minih` files. Put them in the **same directory** as the `.mini` plugin file. Each `.minih` file must use the same outer markers and C++ section delimiters:

```text
+/mini-dev\+
!cpp!
:;:
#pragma once

inline int helper_value() {
    return 42;
}
:;:
?cpp?
-/mini+dev\-
```

The real file may be named `helper.minih`, but C++ source must include it using the ordinary C++ header spelling:

```cpp
#include "helper.h"
```

During compilation, Mini extracts `helper.minih` and stages it as `helper.h`. The header body must therefore contain valid C++ declarations/definitions, not Mini syntax. Normal compiler include rules apply; include standard headers as `<string>`, `<vector>`, `<map>`, and so on.

## 5. Platform and compiler constraints

- The plugin build command is `g++`. Mini checks that it exists and prints installation guidance if it is missing.
- On Windows, use MinGW-w64 g++ and build a DLL-compatible shared library. Mini stores it as `.miniplugin` and loads it with the Windows dynamic library loader.
- On Linux, g++ creates an ELF shared object (`-shared -fPIC`) stored as `.miniplugin`.
- On macOS, the g++ command supplied by Apple Command Line Tools (normally an Apple Clang driver) creates a dynamic library stored as `.miniplugin`.
- A plugin binary is platform-specific. A Windows plugin cannot be loaded directly by Linux or macOS Mini, and vice versa.
- Do not use Windows-only headers or DLL APIs in cross-platform plugin code unless the code is guarded with `#if defined(_WIN32)` and a platform-specific implementation is provided. Use `#elif defined(__APPLE__)` for macOS and `#elif defined(__linux__)` for Linux where needed.
- Put OS-specific `#include` directives and implementation code directly in the plugin `.mini` file's `!cpp!` section. Put reusable custom declarations/helpers in nearby `.minih` files and include them with their ordinary C++ spelling, e.g. `#include "helper.h"`. The plugin builder stages `helper.minih` as `helper.h`.
- Prefer native APIs and libraries for the OS where the plugin will run. Include only headers available on that target OS, and document external framework/library dependencies. Do not assume a Windows DLL can be loaded by Linux/macOS Mini or vice versa.
- Wine is optional. On Linux/macOS it can be used to run some Windows build tools or a Windows build of Mini when a Windows DLL is specifically required. Wine itself is not a compiler: a Windows-targeting compiler/toolchain creates the DLL, and Wine does not convert a Windows DLL into a native Linux/macOS library. Mini chooses linker flags for the OS it was built on, so native Linux/macOS `devc` creates a host-native plugin; use Windows Mini with a Windows-targeted MinGW-w64 toolchain (on Windows or in a configured Wine environment) for a Windows DLL. For a native Linux/macOS plugin, use the host's g++/Clang and native APIs instead.
- If a requested feature requires a window, use a cross-platform GUI library when possible, or provide separate guarded implementations for Windows, macOS and Linux. Clearly document each dependency and supported platform.

## 6. Important security and binary facts

The output `.miniplugin` is a compiled native shared-library binary with symbol stripping/optimization. It does not contain the original source unless the user opted into open-source preservation with `*$open$*`.

Do **not** claim it is impossible to decompile or reverse-engineer. Native binaries can be disassembled and analyzed. No packaging format can guarantee that source code is unrecoverable from a distributed native executable. Do not add homemade encryption and claim it solves this problem.

A plugin runs native code with the same permissions as the Mini process. Never include malware, credential theft, hidden persistence, destructive operations, or unsafe behavior. Document dependencies and side effects. Load only trusted plugins.

## 7. Expected AI workflow

Before producing files:

1. Understand the user's feature request and list the commands the plugin will add.
2. Decide which C++ standard headers and external libraries are needed.
3. Design a small command API with clear argument syntax and helpful errors.
4. Split reusable declarations into `.minih` headers only when useful.
5. Keep all C++ implementation inside the `!cpp!` ... `?cpp?` section.
6. Ensure the required `mini_plugin_init` export registers every command.
7. Check that the generated source is valid C++17 and that every referenced `.h` has a matching `.minih` file or is a standard/dependency header.
8. Provide the full `.mini` plugin source and all `.minih` companion files, not pseudocode.
9. Explain that users enter `dev` first in the interactive console; then use `devc :;: plugin_name :;:` to locate and build `plugin_name.mini`, or `devp :;: plugin_file.mini :;:` for explicit paths. Document `normal` to return to the ordinary console and `add :;: plugin_name :;:` to load the binary.

## 8. Minimal complete example

A plugin file named `hello.mini`:

```text
+/mini-dev\+
*$open$*
0gcc0
g++ :;: -Wall -Wextra :;:
add :;: hello :;:
!cpp!
:;:
#include <string>

static MiniPluginAPI* miniApi = nullptr;

static void hello_command(const char* arguments) {
    const std::string who = arguments ? arguments : "friend";
    miniApi->println((std::string("Hello from Mini plugin: ") + who).c_str());
}

extern "C" MINI_PLUGIN_EXPORT void mini_plugin_init(MiniPluginAPI* api) {
    miniApi = api;
    api->register_command("hello", hello_command);
}
:;:
?cpp?
-/mini+dev\-
```

Build it:

```text
devc :;: hello :;:
```

Use it from a normal Mini program:

```mini
add :;: hello :;:
hello "world"
```

Now create the requested plugin. Preserve every delimiter and export requirement exactly, implement real C++17 code, and include all required `.minih` files.
