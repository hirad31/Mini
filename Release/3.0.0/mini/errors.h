#pragma once
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

struct RuntimeError {
    string message;
    string filename;
    int line;
    vector<string> stackTrace;
    
    RuntimeError(const string& msg, const string& file = "<input>", int l = 0)
        : message(msg), filename(file), line(l) {}
    
    string toString() const {
        string result = "Error";
        if (!filename.empty() && filename != "<input>") {
            result += " in " + filename;
        }
        if (line > 0) {
            result += " at line " + to_string(line);
        }
        result += ": " + message;
        return result;
    }
};

class MiniException : public runtime_error {
public:
    RuntimeError error;
    MiniException(const RuntimeError& err)
        : runtime_error(err.message), error(err) {}
};
