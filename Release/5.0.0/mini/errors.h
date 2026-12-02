#pragma once

#include "common.h"
#include <stdexcept>

// ============================================================================================
//                                    ERROR TYPE ENUM
// ============================================================================================
enum class ErrorType {
    Syntax,
    Runtime,
    Type,
    Reference
};

string errorTypeToString(ErrorType type);

// ============================================================================================
//                                    RUNTIME ERROR STRUCT
// ============================================================================================
struct RuntimeError {
    string message;
    string filename;
    int line;
    int column;
    ErrorType errorType;
    string suggestion;
    vector<string> stackTrace;

    RuntimeError(const string& msg, const string& file = "<input>",
                 int l = 0, int col = 0,
                 ErrorType type = ErrorType::Runtime,
                 const string& hint = "")
        : message(msg), filename(file), line(l), column(col),
          errorType(type), suggestion(hint) {}

    string toString() const;
};

// ============================================================================================
//                                    MINI EXCEPTION CLASS
// ============================================================================================
class MiniException : public runtime_error {
public:
    RuntimeError error;

    MiniException(const RuntimeError& err)
        : runtime_error(err.message), error(err) {}
};

// ============================================================================================
//                                    ERROR / WARNING OUTPUT FUNCTIONS
// ============================================================================================

// Enhanced error output:
//   Error [Type] at line N, column N: message
//     source line
//              ^
//   Suggestion: ...
void printError(const string& message);
void printError(const RuntimeError& err);

void printWarning(const string& message);
void printDebug(const string& message);
void printInfo(const string& message);
void printSuccess(const string& message);
void printTrace(const string& message);
