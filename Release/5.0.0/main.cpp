#include "mini/version.h"
#include "mini/common.h"
#include "mini/utilities.h"
#include "mini/errors.h"
#include "mini/values.h"
#include "mini/interpreter.h"
#include "mini/repl.h"
#include "mini/graphics.h"
#include "mini/filesystem_ops.h"
#include "mini/builtins.h"
#include "mini/compiler.h"
#include "mini/plugin_manager.h"

static void printBanner() {
    cout << colorize(MINI_VERSION_FULL, COLOR_BRIGHT_CYAN) << endl;
    cout << colorize("Type 'help' for commands, 'exit' to quit", COLOR_BRIGHT_CYAN) << endl;
    cout << endl;
}

int main(int argc, char* argv[]) {
    srand((unsigned int)time(NULL));
    initSystemVariables();
    colorOutput = true;
    quietMode = true;
    miniExecutablePath = "";
#ifdef _WIN32
    char exeBuf[MAX_PATH];
    DWORD exeLen = GetModuleFileNameA(NULL, exeBuf, MAX_PATH);
    if (exeLen > 0) miniExecutablePath.assign(exeBuf, exeLen);
#elif defined(__APPLE__)
    char exeBuf[4096];
    uint32_t exeLen = sizeof(exeBuf);
    if (_NSGetExecutablePath(exeBuf, &exeLen) == 0)
        miniExecutablePath = filesystem::absolute(filesystem::path(exeBuf)).string();
#else
    char exeBuf[4096];
    ssize_t exeLen = readlink("/proc/self/exe", exeBuf, sizeof(exeBuf) - 1);
    if (exeLen > 0) { exeBuf[exeLen] = '\0'; miniExecutablePath = exeBuf; }
#endif

    vector<string> positional;
    bool showHelp = false;
    bool showVersion = false;
    bool compileRequested = false;
    bool devpRequested = false;

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        string low = toLower(arg);
        if (low == "--nocolor" || low == "--no-color" || low == "-nocolor") {
            colorOutput = false;
        } else if (low == "-h" || low == "--help") {
            showHelp = true;
        } else if (low == "-v" || low == "--version") {
            showVersion = true;
        } else if (low == "--compile" || low == "-c") {
            compileRequested = true;
        } else if (low == "devp" || low == "--devp") {
            devpRequested = true;
        } else {
            positional.push_back(arg);
        }
    }

#ifdef _WIN32
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD consoleMode = 0;
    if (consoleHandle != INVALID_HANDLE_VALUE && GetConsoleMode(consoleHandle, &consoleMode))
        SetConsoleMode(consoleHandle, consoleMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
    if (devpRequested) {
        string pluginSource;
        if (!positional.empty()) {
            if (positional[0] == ":;:" && positional.size() >= 3) pluginSource = positional[1];
            else pluginSource = positional[0];
        }
        if (pluginSource.empty()) {
            printError("Usage: mini devp plugin.mini  (or: mini devp :;: plugin.mini :;:)");
            return 1;
        }
        return compileMiniPlugin(pluginSource) ? 0 : 1;
    }
    if (showHelp) {
        builtin_help(vector<string>());
        return 0;
    }
    if (showVersion) {
        cout << MINI_VERSION_FULL << endl;
        cout << "Author: " << MINI_AUTHOR << endl;
        cout << "Copyright: " << MINI_COPYRIGHT << endl;
        return 0;
    }
    if (compileRequested) {
        if (positional.empty()) {
            printError("Usage: mini --compile file.mini [output.exe]");
            return 1;
        }
        string source = positional[0];
        string output;
        if (positional.size() >= 2) output = positional[1];
        else {
            output = source;
            size_t dot = output.rfind('.');
            if (dot != string::npos) output = output.substr(0, dot);
            output += ".exe";
        }
        return compileMiniProgram(source, output) ? 0 : 1;
    }

    if (!positional.empty()) {
        interactiveMode = false;
        string inputFile = positional[0];
        if (fileExists(inputFile)) {
            ifstream file(inputFile.c_str());
            string line;
            while (getline(file, line)) programLines.push_back(line);
            file.close();
            currentFileName = inputFile;
            currentDirectory = getDirectory(inputFile);
            changeDirectory(currentDirectory);
            runProgram();
            cout << endl;
            return 0;
        }
        printError("File not found: " + inputFile);
        return 1;
    }

    // Clear first so no title/banner/control sequence appears over stale text.
    // Script execution and command-line help/version output are left untouched.
    clearScreen();
    setWindowTitle("Mini Language");
    printBanner();
    runREPL();
    return 0;
}
