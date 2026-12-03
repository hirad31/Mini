#include "repl.h"
#include "values.h"
#include "errors.h"
#include "interpreter.h"
#include "graphics.h"
#include "utilities.h"
#include "builtins.h"
#include "filesystem_ops.h"
#include "compiler.h"
#include "plugin_manager.h"

static string getDevpSourceArgument(const string& input) {
    size_t first = input.find(":;:");
    if (first != string::npos) {
        size_t second = input.find(":;:", first + 3);
        if (second != string::npos) return trim(input.substr(first + 3, second - first - 3));
    }
    return trim(input.substr(4));
}

static bool isConsoleCommand(const string& input, const string& command) {
    const string lower = toLower(input);
    return lower == command ||
        (lower.size() > command.size() &&
         lower.compare(0, command.size(), command) == 0 &&
         isspace((unsigned char)lower[command.size()]));
}

static void printREPLPrompt() {
    // Read the process working directory each time: both Mini's `cd` and the
    // developer console's `cd` update the same operating-system directory.
    const string cwd = getCurrentDirectory();
    if (developerMode) {
        cout << colorize("MINI-DEV", COLOR_BRIGHT_GREEN)
             << colorize(" (" + cwd + ") > ", COLOR_GREEN);
    } else {
        // Keep the regular prompt minimal: only the current working directory.
        cout << colorize("<" + cwd + "> ", COLOR_GREEN);
    }
    cout.flush();
}

static void enterDeveloperMode() {
    developerMode = true;
    if (colorOutput) cout << "\033[0m";
    clearScreen();
    setWindowTitle("Mini Developer Console");
    cout << colorize("  +------------------------------------------+", COLOR_BRIGHT_GREEN) << endl;
    cout << colorize("  |          MINI DEVELOPER CONSOLE          |", COLOR_BRIGHT_GREEN) << endl;
    cout << colorize("  |             PLUGIN WORKSHOP              |", COLOR_BRIGHT_GREEN) << endl;
    cout << colorize("  +------------------------------------------+", COLOR_BRIGHT_GREEN) << endl << endl;
    cout << colorize("Mini Developer Console 5.0.0", COLOR_BRIGHT_GREEN) << endl;
    cout << colorize("Type help for plugin instructions, or normal to return.", COLOR_GREEN) << endl;
}

static void leaveDeveloperMode() {
    developerMode = false;
    if (colorOutput) cout << "\033[0m";
    clearScreen();
    setWindowTitle("Mini Language");
    cout << colorize(MINI_VERSION_FULL, COLOR_BRIGHT_CYAN) << endl;
    cout << colorize("Type 'help' for commands, 'exit' to quit", COLOR_BRIGHT_CYAN) << endl;
    cout << endl;
}

void runREPL() {
    interactiveMode = true;
    string input;
    while (true) {
        printREPLPrompt();
        if (!getline(cin, input)) break;
        input = trim(input);
        if (input.empty()) continue;

        const string lowerInput = toLower(input);

        if (input == "exit" || input == "quit") {
            if (colorOutput) cout << "\033[0m";
            cout << colorize("Goodbye!", COLOR_BRIGHT_CYAN) << endl;
            break;
        }

        if (input == "help" || input == "?") {
            if (developerMode) builtin_dev_help();
            else builtin_help(vector<string>());
            continue;
        }

        // `normal` (also `main` / `exitdev`) returns from the restricted
        // developer workspace without terminating the Mini process.
        if (developerMode && (lowerInput == "normal" || lowerInput == "main" || lowerInput == "exitdev")) {
            leaveDeveloperMode();
            continue;
        }

        if (!developerMode && lowerInput == "dev") {
            enterDeveloperMode();
            continue;
        }

        const bool isDevcCommand = isConsoleCommand(input, "devc");
        const bool isDevpCommand = isConsoleCommand(input, "devp");
        if (isDevcCommand || isDevpCommand) {
            if (!developerMode) {
                printWarning("This command is only available in developer mode. Type 'dev' first.");
                continue;
            }

            if (isDevcCommand) {
                string name = getDevpSourceArgument(input);
                if (name.size() >= 2 && ((name.front() == '"' && name.back() == '"') || (name.front() == '\'' && name.back() == '\'')))
                    name = name.substr(1, name.size() - 2);
                if (name.empty()) printError("Usage: devc :;: plugin_name :;:");
                else compileMiniPluginByName(name);
            } else {
                string source = getDevpSourceArgument(input);
                if (source.size() >= 2 && ((source.front() == '"' && source.back() == '"') || (source.front() == '\'' && source.back() == '\'')))
                    source = source.substr(1, source.size() - 2);
                if (source.empty()) printError("Usage: devp :;: plugin.mini :;:");
                else compileMiniPlugin(source);
            }
            continue;
        }

        if (developerMode) {
            const bool isCdCommand = lowerInput == "cd" || isConsoleCommand(input, "cd");
            if (isCdCommand) {
                builtin_cd({trim(input.size() > 2 ? input.substr(2) : string())});
                continue;
            }
            if (lowerInput == "pwd") {
                builtin_pwd({});
                continue;
            }
            printWarning("Developer console is restricted. Use help, devc, devp, cd, pwd, normal or exit.");
            continue;
        }

        if (input == "clear" || input == "cls") {
            clearScreen();
            cout << colorize(MINI_VERSION_FULL, COLOR_BRIGHT_CYAN) << endl;
            cout << colorize("Type 'help' for commands, 'exit' to quit", COLOR_BRIGHT_CYAN) << endl;
            cout << endl;
            continue;
        }

        if (input.find("compile ") == 0) {
            vector<string> a = splitWhitespaceArgs(input.substr(8));
            if (!a.empty()) {
                string filename = getValueAsString(a[0]);
                string output;
                if (a.size() >= 2) output = getValueAsString(a[1]);
                else { output = filename; size_t dot = output.rfind('.'); if (dot != string::npos) output = output.substr(0, dot); output += ".exe"; }
                compileMiniProgram(filename, output);
            }
            continue;
        }

        if (input.find("edit ") == 0) {
            vector<string> a = splitWhitespaceArgs(input.substr(5));
            builtin_edit(a);
            continue;
        }

        if (input.find("load ") == 0) {
            string filename = input.substr(5);
            filename = trim(filename);
            if (fileExists(filename)) {
                programLines.clear();
                ifstream file(filename.c_str());
                string line;
                while (getline(file, line)) programLines.push_back(line);
                file.close();
                currentFileName = filename;
                currentDirectory = getDirectory(filename);
                changeDirectory(currentDirectory);
                runProgram();
                cout << endl;
            } else {
                printError("File not found: " + filename);
            }
            continue;
        }

        programLines.clear();
        programLines.push_back(input);
        runProgram();
        cout << endl;
    }
    if (developerMode && colorOutput) cout << "\033[0m" << endl;
    developerMode = false;
}
