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

int main(int argc, char* argv[]) {
    srand((unsigned int)time(NULL));
    initSystemVariables();

    setWindowTitle("Mini Language");
    colorOutput = true;
    quietMode = true;

    if (argc > 1) {
        string inputFile = argv[1];
        if (inputFile == "-h" || inputFile == "--help") {
            builtin_help(vector<string>());
            return 0;
        }
        if (inputFile == "-v" || inputFile == "--version") {
            cout << MINI_VERSION_FULL << endl;
            cout << "Author: " << MINI_AUTHOR << endl;
            cout << "Copyright: " << MINI_COPYRIGHT << endl;
            return 0;
        }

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
        } else {
            printError("File not found: " + inputFile);
            return 1;
        }
    }

    runREPL();
    return 0;
}
