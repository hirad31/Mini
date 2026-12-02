#include "repl.h"
#include "values.h"
#include "errors.h"
#include "interpreter.h"
#include "graphics.h"
#include "utilities.h"
#include "builtins.h"
#include "filesystem_ops.h"

void runREPL() {
    cout << colorize(MINI_VERSION_FULL, COLOR_BRIGHT_CYAN) << endl;
    cout << colorize("Type 'help' for commands, 'exit' to quit", COLOR_BRIGHT_CYAN) << endl;
    cout << endl;

    string input;
    while (true) {
        cout << colorize("> ", COLOR_GREEN);
        getline(cin, input);

        if (input == "exit" || input == "quit") {
            cout << colorize("Goodbye!", COLOR_BRIGHT_CYAN) << endl;
            break;
        }

        if (input == "help" || input == "?") {
            builtin_help(vector<string>());
            continue;
        }

        if (input == "clear" || input == "cls") {
            clearScreen();
            cout << colorize(MINI_VERSION_FULL, COLOR_BRIGHT_CYAN) << endl;
            cout << colorize("Type 'help' for commands, 'exit' to quit", COLOR_BRIGHT_CYAN) << endl;
            cout << endl;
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

        if (input.empty()) continue;

        programLines.clear();
        programLines.push_back(input);
        runProgram();
        cout << endl;
    }
}
