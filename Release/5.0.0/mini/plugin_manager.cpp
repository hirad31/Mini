#include "plugin_manager.h"
#include "plugin_api.h"
#include "filesystem_ops.h"
#include "utilities.h"
#include "errors.h"
#include "values.h"

namespace fs = std::filesystem;

namespace {
struct ParsedPlugin {
    string name;
    string cppCode;
    string compilerFlags;
    bool openSource = false;
};

static unordered_map<string, void*> loadedHandles;
static unordered_map<string, MiniPluginCommand> pluginCommands;
static string pluginApiStringBuffer;

static string pathString(const fs::path& path) {
    fs::path copy = path;
    copy.make_preferred();
    return copy.string();
}

static string executableDirectory() {
    if (!miniExecutablePath.empty()) {
        fs::path executable(miniExecutablePath);
        if (executable.has_parent_path()) return pathString(executable.parent_path());
    }
    return pathString(fs::current_path());
}

static string joinPath(const string& a, const string& b) {
    return pathString(fs::path(a) / fs::path(b));
}

static string shellQuote(const string& value) {
#ifdef _WIN32
    string out = "\"";
    for (char c : value) {
        if (c == '"') out += '\\';
        out += c;
    }
    out += "\"";
    return out;
#else
    string out = "'";
    for (char c : value) {
        if (c == '\'') out += "'\\''";
        else out += c;
    }
    out += "'";
    return out;
#endif
}

static bool readLines(const string& path, vector<string>& lines) {
    ifstream input(path.c_str(), ios::binary);
    if (!input.is_open()) return false;
    string line;
    while (getline(input, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(line);
    }
    if (!lines.empty() && lines[0].size() >= 3 &&
        (unsigned char)lines[0][0] == 0xEF && (unsigned char)lines[0][1] == 0xBB &&
        (unsigned char)lines[0][2] == 0xBF) lines[0].erase(0, 3);
    return true;
}

static string textBetweenMarkers(const string& line, const string& marker) {
    size_t first = line.find(marker);
    if (first == string::npos) return "";
    size_t second = line.find(marker, first + marker.size());
    if (second == string::npos) return trim(line.substr(first + marker.size()));
    return trim(line.substr(first + marker.size(), second - first - marker.size()));
}

static bool parsePluginDocument(const string& path, ParsedPlugin& parsed, bool isHeader = false) {
    vector<string> lines;
    if (!readLines(path, lines)) {
        printError("Cannot read plugin source: " + path);
        return false;
    }
    if (lines.size() < 5 || trim(lines.front()) != "+/mini-dev\\+" || trim(lines.back()) != "-/mini+dev\\-") {
        printError("Invalid plugin file. It must start with +/mini-dev\\+ and end with -/mini+dev\\-.");
        return false;
    }

    size_t cppStart = string::npos;
    size_t cppEnd = string::npos;
    for (size_t i = 1; i + 1 < lines.size(); ++i) {
        if (trim(lines[i]) == "!cpp!") { cppStart = i; break; }
    }
    if (cppStart == string::npos) {
        printError("Plugin is missing the !cpp! section.");
        return false;
    }
    for (size_t i = cppStart + 1; i + 1 < lines.size(); ++i) {
        if (trim(lines[i]) == "?cpp?") { cppEnd = i; break; }
    }
    if (cppEnd == string::npos || cppEnd <= cppStart + 1) {
        printError("Plugin is missing the closing ?cpp? marker.");
        return false;
    }

    if (!isHeader) {
        parsed.openSource = false;
        parsed.compilerFlags.clear();
        for (size_t i = 1; i < cppStart; ++i) {
            string meta = trim(lines[i]);
            if (meta == "*$open$*") parsed.openSource = true;
            if (startsWith(toLower(meta), "add")) {
                string value = textBetweenMarkers(meta, ":;:");
                if (!value.empty()) parsed.name = value;
            }
            if (startsWith(toLower(meta), "g++")) {
                string value = textBetweenMarkers(meta, ":;:");
                if (!value.empty()) parsed.compilerFlags = value;
                else {
                    size_t pos = meta.find("g++");
                    parsed.compilerFlags = trim(meta.substr(pos + 3));
                }
            }
        }
    }

    size_t codeStart = cppStart + 1;
    size_t codeEnd = cppEnd;
    if (codeStart < codeEnd && trim(lines[codeStart]) == ":;:") ++codeStart;
    if (codeEnd > codeStart && trim(lines[codeEnd - 1]) == ":;:") --codeEnd;

    ostringstream code;
    for (size_t i = codeStart; i < codeEnd; ++i) code << lines[i] << '\n';
    parsed.cppCode = code.str();
    if (trim(parsed.cppCode).empty()) {
        printError("The C++ code section is empty.");
        return false;
    }
    return true;
}

static string safePluginName(string name) {
    name = trim(name);
    if (endsWith(toLower(name), ".miniplugin")) name.resize(name.size() - 11);
    else if (endsWith(toLower(name), ".minicpp")) name.resize(name.size() - 8);
    if (endsWith(toLower(name), ".mini")) name.resize(name.size() - 5);
    if (name.empty()) return "";
    for (char c : name) {
        if (!(isalnum((unsigned char)c) || c == '_' || c == '-')) return "";
    }
    return name;
}

static bool compilerAvailable(const string& compiler) {
#ifdef _WIN32
    string command = shellQuote(compiler) + " --version >NUL 2>&1";
#else
    string command = shellQuote(compiler) + " --version >/dev/null 2>&1";
#endif
    return system(command.c_str()) == 0;
}

static void apiRegisterCommand(const char* name, MiniPluginCommand callback) {
    if (!name || !callback) return;
    string command = toLower(trim(name));
    if (command.empty()) return;
    for (char c : command) {
        if (!(isalnum((unsigned char)c) || c == '_')) return;
    }
    pluginCommands[command] = callback;
}

static void apiPrint(const char* value) {
    if (value) cout << value;
}

static void apiPrintln(const char* value) {
    if (value) cout << value;
    cout << endl;
}

static double apiGetNumber(const char* name) {
    if (!name) return 0.0;
    string key(name);
    if (doubleVars.count(key)) return doubleVars[key];
    if (intVars.count(key)) return intVars[key];
    if (boolVars.count(key)) return boolVars[key] ? 1.0 : 0.0;
    return 0.0;
}

static void apiSetNumber(const char* name, double value) {
    if (!name || !*name) return;
    string key(name);
    doubleVars[key] = value;
    intVars[key] = (int)value;
}

static const char* apiGetString(const char* name) {
    pluginApiStringBuffer.clear();
    if (name) pluginApiStringBuffer = getValueAsString(name);
    return pluginApiStringBuffer.c_str();
}

static void apiSetString(const char* name, const char* value) {
    if (!name || !*name) return;
    strVars[name] = value ? value : "";
}

static void apiReportError(const char* message) {
    printError(message ? message : "Plugin reported an unspecified error.");
}

static MiniPluginAPI pluginApi = {
    1,
    apiRegisterCommand,
    apiPrint,
    apiPrintln,
    apiGetNumber,
    apiSetNumber,
    apiGetString,
    apiSetString,
    apiReportError
};

static string defaultCompiler() {
    const char* configured = getenv("CXX");
    if (configured && *configured) return configured;
    return "g++";
}
}

string getPluginDirectory() {
    return joinPath(executableDirectory(), "plugins");
}

bool compileMiniPlugin(const string& miniSourcePath, const string& requestedName) {
    ParsedPlugin parsed;
    if (!parsePluginDocument(miniSourcePath, parsed, false)) return false;
    string name = safePluginName(requestedName.empty() ? parsed.name : requestedName);
    if (name.empty()) name = safePluginName(fs::path(miniSourcePath).stem().string());
    if (name.empty()) {
        printError("Invalid plugin name. Use only letters, numbers, '_' or '-'.");
        return false;
    }

    const string compiler = defaultCompiler();
    if (!compilerAvailable(compiler)) {
        printError("C++ compiler '" + compiler + "' was not found. Install g++ first, then run devp again.");
#ifdef _WIN32
        cout << "Windows: install MinGW-w64 (g++), for example through MSYS2." << endl;
#elif defined(__APPLE__)
        cout << "macOS: install Apple Command Line Tools with: xcode-select --install" << endl;
#else
        cout << "Debian/Ubuntu/Linux Mint: sudo apt install g++" << endl;
        cout << "Fedora: sudo dnf install gcc-c++ | Arch: sudo pacman -S gcc" << endl;
#endif
        return false;
    }

    fs::path outputDirectory(getPluginDirectory());
    fs::path sourcePath(miniSourcePath);
    fs::path sourceDirectory = sourcePath.has_parent_path() ? sourcePath.parent_path() : fs::current_path();
    fs::path stageDirectory = outputDirectory / (".build_" + name);
    fs::path outputPath = outputDirectory / (name + ".miniplugin");

    try {
        fs::create_directories(outputDirectory);
        if (fs::exists(stageDirectory)) fs::remove_all(stageDirectory);
        fs::create_directories(stageDirectory);
    } catch (const exception& e) {
        printError(string("Cannot prepare plugin build directory: ") + e.what());
        return false;
    }

    fs::path stagedSource = stageDirectory / (name + ".cpp");
    {
        ofstream apiHeader((stageDirectory / "plugin_api.h").string().c_str(), ios::binary);
        if (!apiHeader.is_open()) {
            printError("Cannot create the Mini plugin API header.");
            fs::remove_all(stageDirectory);
            return false;
        }
        apiHeader << R"MINIAPI(#pragma once
#include <stdint.h>
#if defined(_WIN32)
#  if defined(MINI_PLUGIN_BUILD)
#    define MINI_PLUGIN_EXPORT __declspec(dllexport)
#  else
#    define MINI_PLUGIN_EXPORT __declspec(dllimport)
#  endif
#else
#  define MINI_PLUGIN_EXPORT __attribute__((visibility("default")))
#endif
#ifdef __cplusplus
extern "C" {
#endif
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
typedef void (*MiniPluginInit)(MiniPluginAPI* api);
#ifdef __cplusplus
}
#endif
)MINIAPI";
    }
    {
        ofstream cpp(stagedSource.string().c_str(), ios::binary);
        if (!cpp.is_open()) {
            printError("Cannot create temporary C++ source for plugin.");
            fs::remove_all(stageDirectory);
            return false;
        }
        cpp << "#define MINI_PLUGIN_BUILD 1\n#include \"plugin_api.h\"\n" << parsed.cppCode;
    }

    // Convert nearby .minih files into ordinary .h files for the C++ compiler.
    for (const auto& entry : fs::directory_iterator(sourceDirectory)) {
        if (!entry.is_regular_file() || toLower(entry.path().extension().string()) != ".minih") continue;
        ParsedPlugin header;
        if (!parsePluginDocument(entry.path().string(), header, true)) {
            fs::remove_all(stageDirectory);
            return false;
        }
        fs::path headerPath = stageDirectory / entry.path().filename();
        headerPath.replace_extension(".h");
        ofstream headerOut(headerPath.string().c_str(), ios::binary);
        if (!headerOut.is_open()) {
            printError("Cannot create temporary header: " + headerPath.string());
            fs::remove_all(stageDirectory);
            return false;
        }
        headerOut << header.cppCode;
    }

    string flags = parsed.compilerFlags;
    string command = shellQuote(compiler) + " -std=c++17 -O2 -s";
#ifdef _WIN32
    command += " -shared -static-libgcc -static-libstdc++";
#elif defined(__APPLE__)
    command += " -dynamiclib";
#else
    command += " -shared -fPIC";
#endif
    if (!flags.empty()) command += " " + flags;
    command += " -I" + shellQuote(pathString(stageDirectory));
    command += " -I" + shellQuote(pathString(sourceDirectory));
    command += " -o " + shellQuote(pathString(outputPath));
    command += " " + shellQuote(pathString(stagedSource));

    cout << colorize("[MINI-DEV] Compiling plugin: " + name, COLOR_BRIGHT_CYAN) << endl;
    const int result = system(command.c_str());
    fs::remove_all(stageDirectory);
    if (result != 0 || !fs::exists(outputPath)) {
        printError("Plugin compilation failed. Check the g++ diagnostics above.");
        return false;
    }

    if (parsed.openSource) {
        fs::path sourceOutput = outputDirectory / "source" / name;
        try {
            fs::create_directories(sourceOutput);
            fs::copy_file(sourcePath, sourceOutput / (name + ".mini"), fs::copy_options::overwrite_existing);
            for (const auto& entry : fs::directory_iterator(sourceDirectory)) {
                if (entry.is_regular_file() && toLower(entry.path().extension().string()) == ".minih")
                    fs::copy_file(entry.path(), sourceOutput / entry.path().filename(), fs::copy_options::overwrite_existing);
            }
        } catch (const exception& e) {
            printWarning(string("Plugin was built, but open-source files could not be copied: ") + e.what());
        }
    }

    cout << colorize("[MINI-DEV] Built: " + pathString(outputPath), COLOR_BRIGHT_GREEN) << endl;
    cout << "The .miniplugin file is a native compiled library, not encrypted. Native binaries can still be reverse-engineered." << endl;
    return true;
}

bool compileMiniPluginByName(const string& requestedPluginName) {
    string name = safePluginName(requestedPluginName);
    if (name.empty()) {
        printError("devc syntax: devc :;: plugin_name :;:");
        return false;
    }

    const fs::path cwd = fs::current_path();
    const fs::path exeDir = fs::path(executableDirectory());
    const fs::path pluginDir = fs::path(getPluginDirectory());
    const string sourceFileName = name + ".mini";

    vector<fs::path> candidates = {
        cwd / sourceFileName,
        cwd / "plugins" / sourceFileName,
        cwd / "examples" / "plugins" / sourceFileName,
        cwd / "plugins" / "source" / name / sourceFileName,
        exeDir / sourceFileName,
        exeDir / "plugins" / sourceFileName,
        exeDir / "examples" / "plugins" / sourceFileName,
        pluginDir / "source" / name / sourceFileName
    };

    for (const fs::path& candidate : candidates) {
        try {
            if (fs::exists(candidate) && fs::is_regular_file(candidate)) {
                fs::path absoluteSource = fs::absolute(candidate);
                cout << colorize("[MINI-DEV] Source: " + pathString(absoluteSource), COLOR_BRIGHT_GREEN) << endl;
                return compileMiniPlugin(pathString(absoluteSource), name);
            }
        } catch (const fs::filesystem_error&) {
            // Try the next conventional source location.
        }
    }

    printError("Plugin source not found: " + sourceFileName);
    cout << "Checked the current folder, plugins/, examples/plugins/, and the executable folder." << endl;
    cout << "Place " << sourceFileName << " in one of those locations, or use devp with its full path." << endl;
    return false;
}

bool loadMiniPlugin(const string& requestedName) {
    string name = safePluginName(requestedName);
    if (name.empty()) {
        printError("add syntax: add :;: plugin_name :;:");
        return false;
    }
    string key = toLower(name);
    if (loadedHandles.count(key)) return true;

    fs::path path = fs::path(getPluginDirectory()) / (name + ".miniplugin");
    // Keep old 5.0.0 development builds loadable, while all new builds use
    // the documented .miniplugin suffix.
    if (!fs::exists(path)) {
        fs::path legacyPath = fs::path(getPluginDirectory()) / (name + ".minicpp");
        if (fs::exists(legacyPath)) path = legacyPath;
    }
    if (!fs::exists(path)) {
        printError("Plugin not found: " + path.string());
        cout << "Compile it first in the Mini developer console with: devc :;: " << name << " :;:" << endl;
        return false;
    }

#ifdef _WIN32
    HMODULE handle = LoadLibraryA(path.string().c_str());
    if (!handle) {
        printError("Windows could not load plugin. Check its architecture and required DLLs.");
        return false;
    }
    MiniPluginInit initialize = (MiniPluginInit)GetProcAddress(handle, "mini_plugin_init");
    if (!initialize) {
        FreeLibrary(handle);
        printError("Plugin is missing exported function mini_plugin_init.");
        return false;
    }
    initialize(&pluginApi);
    loadedHandles[key] = (void*)handle;
#else
    void* handle = dlopen(path.string().c_str(), RTLD_NOW | RTLD_LOCAL);
    if (!handle) {
        const char* error = dlerror();
        printError(string("Could not load plugin: ") + (error ? error : "unknown loader error"));
        return false;
    }
    dlerror();
    MiniPluginInit initialize = (MiniPluginInit)dlsym(handle, "mini_plugin_init");
    const char* symbolError = dlerror();
    if (symbolError || !initialize) {
        dlclose(handle);
        printError("Plugin is missing exported function mini_plugin_init.");
        return false;
    }
    initialize(&pluginApi);
    loadedHandles[key] = handle;
#endif
    cout << colorize("[Mini] Plugin loaded: " + name, COLOR_BRIGHT_GREEN) << endl;
    return true;
}

bool executePluginCommand(const string& commandName, const string& arguments) {
    auto found = pluginCommands.find(toLower(commandName));
    if (found == pluginCommands.end()) return false;
    string safeArgs = arguments;
    found->second(safeArgs.c_str());
    return true;
}

void builtin_dev_help() {
    cout << colorize("MINI DEVELOPER CONSOLE | PLUGIN SDK", COLOR_BRIGHT_GREEN) << endl;
    cout << colorize("This is a restricted workspace for building native C++ plugins.", COLOR_GREEN) << endl;
    cout << colorize("Allowed commands: help, devc, devp, cd, pwd, normal, exit", COLOR_GREEN) << endl << endl;

    cout << colorize("1) CREATE A PLUGIN SOURCE", COLOR_BRIGHT_GREEN) << endl;
    cout << "Create a file named greet.mini (the source container is still .mini):" << endl;
    cout << "+/mini-dev\\+" << endl;
    cout << "*$open$*                         Optional: publish readable source" << endl;
    cout << "0gcc0" << endl;
    cout << "g++ :;: -Wall -Wextra :;:       Optional extra g++ compiler flags" << endl;
    cout << "add :;: greet :;:               Output basename (do not add an extension)" << endl;
    cout << "!cpp!" << endl;
    cout << ":;:" << endl;
    cout << "#include \"plugin_api.h\"" << endl;
    cout << "static MiniPluginAPI* mini_api = nullptr;" << endl;
    cout << "static void greet(const char* args) {" << endl;
    cout << "    mini_api->println(args ? args : \"Hello from Mini!\");" << endl;
    cout << "}" << endl;
    cout << "extern \"C\" MINI_PLUGIN_EXPORT void mini_plugin_init(MiniPluginAPI* api) {" << endl;
    cout << "    mini_api = api;" << endl;
    cout << "    api->register_command(\"greet\", greet);" << endl;
    cout << "}" << endl;
    cout << ":;:" << endl;
    cout << "?cpp?" << endl;
    cout << "-/mini+dev\\-" << endl << endl;

    cout << colorize("2) COMPILE FROM THIS CONSOLE", COLOR_BRIGHT_GREEN) << endl;
    cout << "  devc :;: greet :;:              Find greet.mini and compile with g++" << endl;
    cout << "  devp :;: path/greet.mini :;:    Compile a specific source file" << endl;
    cout << "  cd path                         Change the source-search directory" << endl;
    cout << "  cd ..                           Go to the parent directory" << endl;
    cout << "  pwd                             Print the current directory" << endl;
    cout << "  normal                          Return to the normal Mini console" << endl;
    cout << "  main / exitdev                  Aliases for normal" << endl;
    cout << "  exit                            Quit Mini completely" << endl;
    cout << "devc writes plugins/greet.miniplugin beside the Mini executable." << endl;
    cout << "Then, in a normal Mini program, load it with:" << endl;
    cout << "  add :;: greet :;:" << endl;
    cout << "  greet \"Mini developer\"" << endl << endl;

    cout << colorize("3) HEADER FILES", COLOR_BRIGHT_GREEN) << endl;
    cout << "Put helper.minih beside greet.mini. A .minih file uses the same package" << endl;
    cout << "markers and a !cpp! ... ?cpp? section, but contains C++ header code." << endl;
    cout << "Include it with its real C++ name: #include \"helper.h\"" << endl;
    cout << "The builder stages helper.minih as helper.h for g++. Standard C++ headers" << endl;
    cout << "such as <string>, <vector> and <iostream> work normally." << endl;
    cout << "Example helper.minih structure:" << endl;
    cout << "+/mini-dev\\+" << endl;
    cout << "!cpp!" << endl;
    cout << ":;:" << endl;
    cout << "#pragma once" << endl;
    cout << "inline int helper_add(int a, int b) { return a + b; }" << endl;
    cout << ":;:" << endl;
    cout << "?cpp?" << endl;
    cout << "-/mini+dev\\-" << endl << endl;

    cout << colorize("4) MINI PLUGIN API (ABI 1)", COLOR_BRIGHT_GREEN) << endl;
    cout << "  api->register_command(name, callback)  Register a Mini command" << endl;
    cout << "  api->print(text)                       Print without newline" << endl;
    cout << "  api->println(text)                     Print with newline" << endl;
    cout << "  api->get_number(name)                  Read numeric Mini variable" << endl;
    cout << "  api->set_number(name, value)           Write numeric Mini variable" << endl;
    cout << "  api->get_string(name)                  Read string Mini variable" << endl;
    cout << "  api->set_string(name, value)           Write string Mini variable" << endl;
    cout << "  api->report_error(message)             Report a Mini runtime error" << endl;
    cout << "Every plugin must export: mini_plugin_init(MiniPluginAPI* api)." << endl;
    cout << "A command callback has this shape: void command(const char* arguments)." << endl << endl;

    cout << colorize("5) COMPILER, PLATFORMS AND SAFETY", COLOR_BRIGHT_GREEN) << endl;
    cout << "Required compiler command: g++. CXX can select another g++-compatible compiler." << endl;
    cout << "Linux: install g++ (Debian/Ubuntu/Mint: sudo apt install g++)." << endl;
    cout << "macOS: install Apple Command Line Tools: xcode-select --install." << endl;
    cout << "Windows: install MinGW-w64 g++ (for example through MSYS2)." << endl;
    cout << "Output: .miniplugin (DLL on Windows, shared library on Linux/macOS)." << endl;
    cout << "Choose native APIs/libraries for the OS where the plugin will run." << endl;
    cout << "Use #if defined(_WIN32), __linux__ and __APPLE__ for OS-specific code." << endl;
    cout << "Put C++ includes/implementation in !cpp!; custom headers use .minih and" << endl;
    cout << "are included with their normal .h name, e.g. #include \"helper.h\"." << endl;
    cout << "For Windows DLL targets on Linux/macOS, Wine is optional: it can run a" << endl;
    cout << "Windows compiler/toolchain or Windows Mini; the compiler creates the DLL." << endl;
    cout << "Wine itself does not compile or convert a DLL into a native library." << endl;
    cout << "devc uses linker flags for the OS Mini was built for; host g++ makes a" << endl;
    cout << "host-native plugin. For Windows DLLs, use Windows Mini with MinGW-w64." << endl;
    cout << "Put OS-specific includes/code in !cpp! using _WIN32/__APPLE__/__linux__." << endl;
    cout << "*$open$* copies the .mini source and nearby .minih files to plugins/source/." << endl;
    cout << "Without it, only the compiled native plugin is installed. This is not" << endl;
    cout << "cryptographic encryption: native binaries can still be reverse-engineered." << endl;
    cout << "Plugins run native code with Mini's operating-system permissions. Only load" << endl;
    cout << "plugins from developers you trust." << endl;
}
