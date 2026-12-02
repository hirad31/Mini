#include "errors.h"
#include "utilities.h"

// ============================================================================================
//                                    ERROR TYPE CONVERSION
// ============================================================================================
string errorTypeToString(ErrorType type) {
    switch (type) {
        case ErrorType::Syntax:    return "Syntax";
        case ErrorType::Runtime:   return "Runtime";
        case ErrorType::Type:      return "Type";
        case ErrorType::Reference: return "Reference";
        default:                   return "Runtime";
    }
}

// ============================================================================================
//                                    RUNTIME ERROR TO STRING
// ============================================================================================
string RuntimeError::toString() const {
    string result = "Error [";
    result += errorTypeToString(errorType);
    result += "]";
    if (!filename.empty() && filename != "<input>") {
        result += " in " + filename;
    }
    if (line > 0) {
        result += " at line " + to_string(line);
        if (column > 0) {
            result += ", column " + to_string(column);
        }
    }
    result += ": " + message;
    return result;
}

// ============================================================================================
//                                    INTERNAL HELPERS
// ============================================================================================
static string getSourceLine(int lineNum) {
    if (lineNum > 0 && lineNum - 1 < (int)programLines.size()) {
        return programLines[lineNum - 1];
    }
    return "";
}

static string buildCaret(int column, int lineLength) {
    if (column <= 0) return "";
    int pos = column - 1;
    if (pos > lineLength) pos = lineLength;
    return string(pos, ' ') + "^";
}

static string colorPrefix(const string& label, const string& color) {
    if (!colorOutput) return label;
    return color + label + COLOR_RESET;
}

// ============================================================================================
//                                    PRINT ERROR  (simple string overload)
// ============================================================================================
void printError(const string& message) {
    int ln = lineIndex + 1;
    string srcLine = getSourceLine(ln);

    // Header
    string header = colorPrefix("Error", COLOR_BRIGHT_RED);
    header += " [" + errorTypeToString(ErrorType::Runtime) + "]";
    header += " at line " + to_string(ln);
    header += ": " + message;

    cerr << header << endl;

    // Source line with caret
    if (!srcLine.empty()) {
        cerr << colorPrefix("  >> ", COLOR_DIM) << trim(srcLine) << endl;
        cerr << colorPrefix("     ", COLOR_DIM) << "^" << endl;
    }

    errorMessages.push_back(message);
    totalErrors++;
}

// ============================================================================================
//                                    PRINT ERROR  (RuntimeError struct overload)
// ============================================================================================
void printError(const RuntimeError& err) {
    string srcLine = getSourceLine(err.line);

    // Header
    string header = colorPrefix("Error", COLOR_BRIGHT_RED);
    header += " [" + errorTypeToString(err.errorType) + "]";
    if (!err.filename.empty() && err.filename != "<input>") {
        header += " in " + err.filename;
    }
    if (err.line > 0) {
        header += " at line " + to_string(err.line);
        if (err.column > 0) {
            header += ", column " + to_string(err.column);
        }
    }
    header += ": " + err.message;

    cerr << header << endl;

    // Source line with caret
    if (!srcLine.empty()) {
        cerr << colorPrefix("  >> ", COLOR_DIM) << trim(srcLine) << endl;
        string caret = buildCaret(err.column, (int)srcLine.length());
        if (!caret.empty()) {
            cerr << colorPrefix("     ", COLOR_DIM) << caret << endl;
        }
    }

    // Suggestion
    if (!err.suggestion.empty()) {
        cerr << colorPrefix("  Suggestion: ", COLOR_BRIGHT_CYAN) << err.suggestion << endl;
    }

    // Stack trace (if present)
    for (const string& frame : err.stackTrace) {
        cerr << colorPrefix("    at ", COLOR_DIM) << frame << endl;
    }

    errorMessages.push_back(err.message);
    totalErrors++;
}

// ============================================================================================
//                                    PRINT WARNING
// ============================================================================================
void printWarning(const string& message) {
    if (!warningsMode) return;

    int ln = lineIndex + 1;
    string srcLine = getSourceLine(ln);

    string header = colorPrefix("Warning", COLOR_BRIGHT_YELLOW);
    if (ln > 0 && !programLines.empty()) {
        header += " at line " + to_string(ln);
    }
    header += ": " + message;

    cerr << header << endl;

    if (!srcLine.empty()) {
        cerr << colorPrefix("  >> ", COLOR_DIM) << trim(srcLine) << endl;
    }

    warningMessages.push_back(message);
    totalWarnings++;
}

// ============================================================================================
//                                    PRINT DEBUG
// ============================================================================================
void printDebug(const string& message) {
    if (!debugMode) return;

    int ln = lineIndex + 1;
    string header = colorPrefix("Debug", COLOR_CYAN);
    if (ln > 0 && !programLines.empty()) {
        header += " [line " + to_string(ln) + "]";
    }
    header += ": " + message;

    cout << header << endl;
    debugMessages.push_back(message);
}

// ============================================================================================
//                                    PRINT INFO
// ============================================================================================
void printInfo(const string& message) {
    if (quietMode) return;

    cout << colorPrefix("Info", COLOR_GREEN) << ": " << message << endl;
}

// ============================================================================================
//                                    PRINT SUCCESS
// ============================================================================================
void printSuccess(const string& message) {
    if (quietMode) return;

    cout << colorPrefix("Success", COLOR_BRIGHT_GREEN) << ": " << message << endl;
}

// ============================================================================================
//                                    PRINT TRACE
// ============================================================================================
void printTrace(const string& message) {
    if (!traceMode) return;

    int ln = lineIndex + 1;
    string header = colorPrefix("Trace", COLOR_MAGENTA);
    if (ln > 0 && !programLines.empty()) {
        header += " [line " + to_string(ln) + "]";
    }
    header += ": " + message;

    cout << header << endl;
}
