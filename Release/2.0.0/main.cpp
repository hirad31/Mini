#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <algorithm>
#include <functional>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <regex>
#include <queue>
#include <stack>
#include <set>
#include <list>
#include <deque>
#include <chrono>
#include <thread>
#include <mutex>
#include <atomic>
#include <memory>
#include <random>
#include <complex>
#include <bitset>
#include <cctype>
#include <cstring>
#include <cstdio>
#include <clocale>

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#include <direct.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <io.h>
#include <psapi.h>
#else
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include <dlfcn.h>
#endif

using namespace std;

// ============================================================================================
//                                    VERSION AND CONFIGURATION
// ============================================================================================
#define AUTHOR_NAME "Mini Language Team"
#define COPYRIGHT_YEAR "2026"
#define MAX_LINE_LENGTH 8192
#define MAX_VARIABLES 100000
#define MAX_ARRAY_SIZE 1000000
#define MAX_STR_LENGTH 1000000
#define MAX_FUNCTIONS 10000
#define MAX_PROGRAM_SIZE 1000000
#define MAX_RECURSION_DEPTH 2000
#define MAX_INCLUDE_DEPTH 50
#define MAX_LOOP_ITERATIONS 10000000
#define MEMORY_POOL_SIZE 1024 * 1024 * 200

// ============================================================================================
//                                    TYPE DEFINITIONS
// ============================================================================================
typedef map<string, int> IntVarMap;
typedef map<string, string> StrVarMap;
typedef map<string, double> DoubleVarMap;
typedef map<string, bool> BoolVarMap;
typedef map<string, vector<int>> IntArrayMap;
typedef map<string, vector<string>> StrArrayMap;
typedef map<string, vector<double>> DoubleArrayMap;
typedef map<string, map<string, int>> ObjectMap;
typedef map<string, map<string, string>> StrObjectMap;
typedef map<string, vector<int>> ListMap;
typedef map<string, vector<string>> StrListMap;
typedef map<string, pair<int, int>> RangeMap;
typedef map<string, vector<pair<string, string>>> DictMap;
typedef map<string, function<string(vector<string>)>> FunctionMap;
typedef map<string, function<string(vector<string>)>> StrFunctionMap;
typedef map<string, vector<function<void()>>> EventMap;
typedef map<string, vector<pair<string, string>>> MacroMap;
typedef map<string, vector<string>> IncludeMap;

// ============================================================================================
//                                    DATA STRUCTURES
// ============================================================================================
struct VariableInfo {
    string name;
    string type;
    string value;
    int scope;
    bool isConst;
    string fileName;
    int lineNumber;
};

struct FunctionInfo {
    string name;
    vector<string> params;
    vector<string> localVars;
    int startLine;
    int endLine;
    string fileName;
    bool isBuiltin;
    string returnType;
};

struct DebugInfo {
    string fileName;
    int lineNumber;
    string functionName;
    vector<string> callStack;
    map<string, string> localVariables;
};

struct Breakpoint {
    string fileName;
    int lineNumber;
    bool enabled;
    string condition;
    int hitCount;
};

struct ProfilerInfo {
    string functionName;
    int callCount;
    long long totalTime;
    long long minTime;
    long long maxTime;
    vector<long long> callTimes;
};

struct LoopContext {
    int startLine;
    int endLine;
    string type; // "while", "for", "repeat"
    string varName;
    double startVal;
    double endVal;
    double stepVal;
    int iterations;
    bool active;
};

// ============================================================================================
//                                    GLOBAL VARIABLES
// ============================================================================================
IntVarMap intVars;
StrVarMap strVars;
DoubleVarMap doubleVars;
BoolVarMap boolVars;
IntArrayMap intArrays;
StrArrayMap strArrays;
DoubleArrayMap doubleArrays;
ObjectMap objects;
StrObjectMap strObjects;
ListMap lists;
StrListMap strLists;
RangeMap ranges;
DictMap dictionaries;
FunctionMap functions;
StrFunctionMap strFunctions;
EventMap events;
MacroMap macros;
IncludeMap includes;

vector<string> programLines;
vector<string> includePaths;
vector<string> macroDefinitions;
vector<string> errorMessages;
vector<string> warningMessages;
vector<string> debugMessages;
vector<FunctionInfo> functionInfoList;
vector<Breakpoint> breakpoints;
vector<ProfilerInfo> profilerData;
vector<VariableInfo> variableHistory;
vector<DebugInfo> debugStack;
vector<LoopContext> loopStack;

map<string, int> labelMap;
map<string, int> constMap;
map<string, vector<string>> enumMap;
map<string, pair<int, int>> rangeMap;
map<string, vector<string>> typeMap;
map<string, bool> systemVariables;

int lineIndex = 0;
int currentDepth = 0;
int maxDepth = 0;
int totalLines = 0;
int totalFunctions = 0;
int totalErrors = 0;
int totalWarnings = 0;
int recursionDepth = 0;
int includeDepth = 0;
bool g_breakFlag = false;
bool g_continueFlag = false;
// Signals a "return" statement executed inside a function body. executeBlock()
// stops (like it already does for break/continue) as soon as this is raised, so
// return correctly unwinds out of any nested if/while/for blocks inside the function.
// g_returnValueStr holds the returned value pre-formatted as Mini source text
// (e.g. 42, 3.5, true, or "hello" with quotes) so it can be fed straight back into
// setVariable()/print() exactly like any other literal.
bool g_returnFlag = false;
string g_returnValueStr = "";
int g_loopDepth = 0;
int memoryUsed = 0;
long long executionTime = 0;

bool debugMode = false;
bool traceMode = false;
bool stepMode = false;
bool profileMode = false;
bool safeMode = false;
bool strictMode = false;
bool warningsMode = true;
bool optimizeMode = false;
bool colorOutput = true;
bool quietMode = false;
bool interactiveMode = true;
bool echoMode = false;
bool logMode = false;
bool historyMode = true;
bool autoComplete = true;
bool caseSensitive = false;

string currentFileName = "";
string currentFunctionName = "";
string currentDirectory = "";
string outputBuffer = "";
string errorBuffer = "";
string historyBuffer = "";
string inputBuffer = "";

chrono::steady_clock::time_point programStartTime;
chrono::steady_clock::time_point functionStartTime;

// ============================================================================================
//                                    SYSTEM VARIABLES INITIALIZATION
// ============================================================================================
void initSystemVariables() {
    // Standard constants (read-only, like any other system variable)
    systemVariables["PI"] = true;
    systemVariables["E"] = true;
    doubleVars["PI"] = 3.14159265358979323846;
    doubleVars["E"] = 2.71828182845904523536;

    // Random variables
    systemVariables["random"] = true;
    systemVariables["rand_result"] = true;
    intVars["random"] = 0;
    intVars["rand_result"] = 0;
    doubleVars["random"] = 0.0;
    doubleVars["rand_result"] = 0.0;
    strVars["random"] = "";
    strVars["rand_result"] = "";
    
    // Input variables
    systemVariables["input"] = true;
    systemVariables["input_int"] = true;
    systemVariables["input_str"] = true;
    systemVariables["input_float"] = true;
    intVars["input"] = 0;
    intVars["input_int"] = 0;
    doubleVars["input"] = 0.0;
    doubleVars["input_float"] = 0.0;
    strVars["input"] = "";
    strVars["input_str"] = "";
    boolVars["input"] = false;
    
    // Key variables
    systemVariables["key"] = true;
    intVars["key"] = 0;
    strVars["key"] = "";
    
    // String operation results
    systemVariables["len"] = true;
    systemVariables["substr"] = true;
    systemVariables["replace"] = true;
    systemVariables["trim"] = true;
    systemVariables["upper"] = true;
    systemVariables["lower"] = true;
    systemVariables["capitalize"] = true;
    systemVariables["repeat"] = true;
    systemVariables["join"] = true;
    systemVariables["split_size"] = true;
    systemVariables["contains"] = true;
    systemVariables["find"] = true;
    systemVariables["at"] = true;
    
    intVars["len"] = 0;
    intVars["split_size"] = 0;
    intVars["contains"] = 0;
    intVars["find"] = -1;
    boolVars["contains"] = false;
    strVars["substr"] = "";
    strVars["replace"] = "";
    strVars["trim"] = "";
    strVars["upper"] = "";
    strVars["lower"] = "";
    strVars["capitalize"] = "";
    strVars["repeat"] = "";
    strVars["join"] = "";
    strVars["at"] = "";
    
    // Array operation results
    systemVariables["size"] = true;
    systemVariables["popped"] = true;
    intVars["size"] = 0;
    intVars["popped"] = 0;
    doubleVars["popped"] = 0.0;
    strVars["popped"] = "";
    
    // Math results
    systemVariables["sin"] = true;
    systemVariables["cos"] = true;
    systemVariables["tan"] = true;
    systemVariables["sqrt"] = true;
    systemVariables["pow"] = true;
    systemVariables["abs"] = true;
    systemVariables["min"] = true;
    systemVariables["max"] = true;
    systemVariables["clamp"] = true;
    systemVariables["gcd"] = true;
    systemVariables["lcm"] = true;
    systemVariables["factorial"] = true;
    systemVariables["fibonacci"] = true;
    systemVariables["is_prime"] = true;
    systemVariables["lerp"] = true;
    
    intVars["sin"] = 0;
    intVars["cos"] = 0;
    intVars["tan"] = 0;
    intVars["sqrt"] = 0;
    intVars["pow"] = 0;
    intVars["abs"] = 0;
    intVars["min"] = 0;
    intVars["max"] = 0;
    intVars["clamp"] = 0;
    intVars["gcd"] = 0;
    intVars["lcm"] = 0;
    intVars["factorial"] = 0;
    intVars["fibonacci"] = 0;
    intVars["is_prime"] = 0;
    intVars["lerp"] = 0;
    
    doubleVars["sin"] = 0.0;
    doubleVars["cos"] = 0.0;
    doubleVars["tan"] = 0.0;
    doubleVars["sqrt"] = 0.0;
    doubleVars["pow"] = 0.0;
    doubleVars["abs"] = 0.0;
    doubleVars["min"] = 0.0;
    doubleVars["max"] = 0.0;
    doubleVars["clamp"] = 0.0;
    doubleVars["gcd"] = 0.0;
    doubleVars["lcm"] = 0.0;
    doubleVars["factorial"] = 0.0;
    doubleVars["fibonacci"] = 0.0;
    doubleVars["is_prime"] = 0.0;
    doubleVars["lerp"] = 0.0;
    boolVars["is_prime"] = false;
    systemVariables["floor"] = true;
    systemVariables["ceil"] = true;
    systemVariables["round"] = true;
    intVars["floor"] = 0;
    intVars["ceil"] = 0;
    intVars["round"] = 0;
    doubleVars["floor"] = 0.0;
    doubleVars["ceil"] = 0.0;
    doubleVars["round"] = 0.0;
    
    // File operations
    systemVariables["file_content"] = true;
    systemVariables["file_size"] = true;
    systemVariables["file_exists"] = true;
    systemVariables["file_written"] = true;
    systemVariables["file_appended"] = true;
    systemVariables["file_deleted"] = true;
    systemVariables["file_copied"] = true;
    systemVariables["file_moved"] = true;
    systemVariables["file_count"] = true;
    
    strVars["file_content"] = "";
    intVars["file_size"] = 0;
    intVars["file_exists"] = 0;
    intVars["file_written"] = 0;
    intVars["file_appended"] = 0;
    intVars["file_deleted"] = 0;
    intVars["file_copied"] = 0;
    intVars["file_moved"] = 0;
    intVars["file_count"] = 0;
    boolVars["file_exists"] = false;
    boolVars["file_written"] = false;
    boolVars["file_appended"] = false;
    boolVars["file_deleted"] = false;
    boolVars["file_copied"] = false;
    boolVars["file_moved"] = false;
    
    // System
    systemVariables["system_result"] = true;
    systemVariables["return"] = true;
    intVars["system_result"] = 0;
    intVars["return"] = 0;
    doubleVars["return"] = 0.0;
    boolVars["return"] = false;
    strVars["return"] = "";
    systemVariables["time"] = true;
    systemVariables["clock"] = true;
    strVars["time"] = "";
    intVars["clock"] = 0;
    doubleVars["clock"] = 0.0;
}

// ============================================================================================
//                                    UTILITY FUNCTIONS
// ============================================================================================
string trim(const string& s) {
    if (s.empty()) return "";
    size_t start = s.find_first_not_of(" \t\n\r\f\v");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\n\r\f\v");
    return s.substr(start, end - start + 1);
}

string trimLeft(const string& s) {
    size_t start = s.find_first_not_of(" \t\n\r\f\v");
    return (start == string::npos) ? "" : s.substr(start);
}

string trimRight(const string& s) {
    size_t end = s.find_last_not_of(" \t\n\r\f\v");
    return (end == string::npos) ? "" : s.substr(0, end + 1);
}

string stripComments(const string& s) {
    string result = s;
    size_t pos = result.find("//");
    if (pos != string::npos) result = result.substr(0, pos);
    pos = result.find("/*");
    if (pos != string::npos) {
        size_t end = result.find("*/", pos + 2);
        if (end != string::npos) {
            result = result.substr(0, pos) + result.substr(end + 2);
        }
    }
    pos = result.find("#");
    if (pos != string::npos) result = result.substr(0, pos);
    pos = result.find("--");
    if (pos != string::npos) {
        // Don't treat "--" as a comment when it's actually a decrement statement,
        // i.e. it sits at the very end of the line right after a variable name
        // (e.g. "x--"). Comments like "-- note" or "x = 1 -- note" are unaffected.
        bool isDecrementStmt = (pos + 2 == result.length()) && pos > 0 &&
                               (isalnum((unsigned char)result[pos-1]) || result[pos-1] == '_');
        if (!isDecrementStmt) {
            result = result.substr(0, pos);
        }
    }
    return trim(result);
}

string toLower(const string& s) {
    string result = s;
    for (size_t i = 0; i < result.length(); i++) {
        result[i] = tolower(result[i]);
    }
    return result;
}

string toUpper(const string& s) {
    string result = s;
    for (size_t i = 0; i < result.length(); i++) {
        result[i] = toupper(result[i]);
    }
    return result;
}

string capitalize(const string& s) {
    if (s.empty()) return s;
    string result = s;
    result[0] = toupper(result[0]);
    for (size_t i = 1; i < result.length(); i++) {
        result[i] = tolower(result[i]);
    }
    return result;
}

bool startsWith(const string& s, const string& prefix) {
    return s.length() >= prefix.length() && s.compare(0, prefix.length(), prefix) == 0;
}

bool endsWith(const string& s, const string& suffix) {
    return s.length() >= suffix.length() && s.compare(s.length() - suffix.length(), suffix.length(), suffix) == 0;
}

bool contains(const string& s, const string& sub) {
    return s.find(sub) != string::npos;
}

string replaceAll(const string& s, const string& from, const string& to) {
    string result = s;
    size_t pos = 0;
    while ((pos = result.find(from, pos)) != string::npos) {
        result.replace(pos, from.length(), to);
        pos += to.length();
    }
    return result;
}

string replaceFirst(const string& s, const string& from, const string& to) {
    string result = s;
    size_t pos = result.find(from);
    if (pos != string::npos) {
        result.replace(pos, from.length(), to);
    }
    return result;
}

string replaceLast(const string& s, const string& from, const string& to) {
    string result = s;
    size_t pos = result.rfind(from);
    if (pos != string::npos) {
        result.replace(pos, from.length(), to);
    }
    return result;
}

string substring(const string& s, int start, int length = -1) {
    if (start < 0) start = 0;
    if (start >= (int)s.length()) return "";
    if (length < 0 || start + length > (int)s.length()) {
        length = s.length() - start;
    }
    return s.substr(start, length);
}

vector<string> split(const string& s, char delim) {
    vector<string> tokens;
    stringstream ss(s);
    string token;
    while (getline(ss, token, delim)) {
        token = trim(token);
        if (!token.empty()) tokens.push_back(token);
    }
    return tokens;
}

// Splits print-style arguments on top-level commas only, respecting quotes,
// char literals, and (), [] nesting. If there is no top-level comma, the
// entire trimmed input is returned as a single token (so things like
// `print x + y` or `print "hello world"` are not mangled by naive space
// splitting).
vector<string> splitPrintArgs(const string& s) {
    vector<string> tokens;
    string current;
    int depth = 0;
    bool inStr = false;
    bool inChar = false;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (inStr) {
            current += c;
            if (c == '\\' && i + 1 < s.size()) { current += s[++i]; continue; }
            if (c == '"') inStr = false;
            continue;
        }
        if (inChar) {
            current += c;
            if (c == '\'') inChar = false;
            continue;
        }
        if (c == '"') { inStr = true; current += c; continue; }
        if (c == '\'') { inChar = true; current += c; continue; }
        if (c == '(' || c == '[' || c == '{') { depth++; current += c; continue; }
        if (c == ')' || c == ']' || c == '}') { depth--; current += c; continue; }
        if (c == ',' && depth == 0) {
            string t = trim(current);
            if (!t.empty()) tokens.push_back(t);
            current.clear();
            continue;
        }
        current += c;
    }
    string last = trim(current);
    if (!last.empty()) tokens.push_back(last);
    return tokens;
}

vector<string> splitString(const string& s, const string& delim) {
    vector<string> tokens;
    size_t start = 0;
    size_t end = s.find(delim);
    while (end != string::npos) {
        string token = s.substr(start, end - start);
        token = trim(token);
        if (!token.empty()) tokens.push_back(token);
        start = end + delim.length();
        end = s.find(delim, start);
    }
    string last = s.substr(start);
    last = trim(last);
    if (!last.empty()) tokens.push_back(last);
    return tokens;
}

string join(const vector<string>& v, const string& delim) {
    string result;
    for (size_t i = 0; i < v.size(); i++) {
        if (i > 0) result += delim;
        result += v[i];
    }
    return result;
}

string joinString(const vector<string>& v, char delim) {
    string result;
    for (size_t i = 0; i < v.size(); i++) {
        if (i > 0) result += delim;
        result += v[i];
    }
    return result;
}

string repeat(const string& s, int count) {
    if (count <= 0) return "";
    string result;
    for (int i = 0; i < count; i++) {
        result += s;
    }
    return result;
}

string padLeft(const string& s, int width, char pad = ' ') {
    if ((int)s.length() >= width) return s;
    return string(width - s.length(), pad) + s;
}

string padRight(const string& s, int width, char pad = ' ') {
    if ((int)s.length() >= width) return s;
    return s + string(width - s.length(), pad);
}

string padCenter(const string& s, int width, char pad = ' ') {
    if ((int)s.length() >= width) return s;
    int totalPad = width - s.length();
    int leftPad = totalPad / 2;
    int rightPad = totalPad - leftPad;
    return string(leftPad, pad) + s + string(rightPad, pad);
}

string escapeString(const string& s) {
    string result;
    for (char c : s) {
        switch (c) {
            case '\n': result += "\\n"; break;
            case '\t': result += "\\t"; break;
            case '\r': result += "\\r"; break;
            case '\"': result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\'': result += "\\'"; break;
            case '\0': result += "\\0"; break;
            default: result += c; break;
        }
    }
    return result;
}

string unescapeString(const string& s) {
    string result;
    for (size_t i = 0; i < s.length(); i++) {
        if (s[i] == '\\' && i + 1 < s.length()) {
            switch (s[i + 1]) {
                case 'n': result += '\n'; i++; break;
                case 't': result += '\t'; i++; break;
                case 'r': result += '\r'; i++; break;
                case '\"': result += '\"'; i++; break;
                case '\\': result += '\\'; i++; break;
                case '\'': result += '\''; i++; break;
                case '0': result += '\0'; i++; break;
                default: result += s[i]; break;
            }
        } else {
            result += s[i];
        }
    }
    return result;
}

bool isNumber(const string& s) {
    if (s.empty()) return false;
    int start = 0;
    bool hasDot = false;
    bool hasExp = false;
    if (s[0] == '-' || s[0] == '+') start = 1;
    for (int i = start; i < (int)s.length(); i++) {
        if (s[i] == '.') {
            if (hasDot) return false;
            hasDot = true;
        } else if (s[i] == 'e' || s[i] == 'E') {
            if (hasExp) return false;
            hasExp = true;
        } else if (!isdigit(s[i])) {
            return false;
        }
    }
    return true;
}

bool isInteger(const string& s) {
    if (s.empty()) return false;
    int start = 0;
    if (s[0] == '-' || s[0] == '+') start = 1;
    for (int i = start; i < (int)s.length(); i++) {
        if (!isdigit(s[i])) return false;
    }
    return true;
}

bool isBoolean(const string& s) {
    string lower = toLower(s);
    return lower == "true" || lower == "false" || lower == "yes" || lower == "no";
}

bool isAlpha(const string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isalpha(c)) return false;
    }
    return true;
}

bool isAlnum(const string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isalnum(c) && c != '_') return false;
    }
    return true;
}

bool isValidIdentifier(const string& s) {
    if (s.empty()) return false;
    if (!isalpha(s[0]) && s[0] != '_') return false;
    for (char c : s) {
        if (!isalnum(c) && c != '_') return false;
    }
    return true;
}

int parseInt(const string& s) {
    try {
        return stoi(s);
    } catch (...) {
        return 0;
    }
}

double parseDouble(const string& s) {
    try {
        return stod(s);
    } catch (...) {
        return 0.0;
    }
}

long long parseLong(const string& s) {
    try {
        return stoll(s);
    } catch (...) {
        return 0;
    }
}

// ============================================================================================
//                                    HASH FUNCTIONS
// ============================================================================================
unsigned long hashDJB2(const string& s) {
    unsigned long hash = 5381;
    for (char c : s) {
        hash = ((hash << 5) + hash) + (unsigned char)c;
    }
    return hash;
}

unsigned long hashSDBM(const string& s) {
    unsigned long hash = 0;
    for (char c : s) {
        hash = (unsigned char)c + (hash << 6) + (hash << 16) - hash;
    }
    return hash;
}

unsigned long hashMurmur(const string& s) {
    unsigned long h = 0x12345678;
    for (char c : s) {
        h ^= (unsigned char)c;
        h *= 0x5bd1e995;
        h ^= h >> 15;
    }
    return h;
}

string md5Hash(const string& s) {
    unsigned long h = 0x67452301;
    for (char c : s) {
        h = ((h << 5) + h) ^ (unsigned char)c;
    }
    stringstream ss;
    ss << hex << setfill('0') << setw(8) << h;
    string result = ss.str();
    while (result.length() < 32) result = "0" + result;
    return result;
}

string sha1Hash(const string& s) {
    unsigned long h = 0x67452301;
    for (char c : s) {
        h = ((h << 7) + h) ^ (unsigned char)c;
    }
    stringstream ss;
    ss << hex << setfill('0') << setw(8) << h;
    string result = ss.str();
    while (result.length() < 40) result = "0" + result;
    return result;
}

// ============================================================================================
//                                    TIME FUNCTIONS
// ============================================================================================
string getCurrentDateTime() {
    time_t now = time(nullptr);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buffer);
}

string getCurrentDate() {
    time_t now = time(nullptr);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", localtime(&now));
    return string(buffer);
}

string getCurrentTime() {
    time_t now = time(nullptr);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%H:%M:%S", localtime(&now));
    return string(buffer);
}

string getCurrentTimeISO() {
    time_t now = time(nullptr);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%SZ", gmtime(&now));
    return string(buffer);
}

long long getTimestamp() {
    return chrono::duration_cast<chrono::milliseconds>(chrono::system_clock::now().time_since_epoch()).count();
}

long long getTimestampMicro() {
    return chrono::duration_cast<chrono::microseconds>(chrono::system_clock::now().time_since_epoch()).count();
}

long long getTimestampNano() {
    return chrono::duration_cast<chrono::nanoseconds>(chrono::system_clock::now().time_since_epoch()).count();
}

string formatDuration(long long ms) {
    long long seconds = ms / 1000;
    long long minutes = seconds / 60;
    long long hours = minutes / 60;
    long long days = hours / 24;
    seconds %= 60;
    minutes %= 60;
    hours %= 24;
    
    stringstream ss;
    if (days > 0) ss << days << "d ";
    if (hours > 0) ss << hours << "h ";
    if (minutes > 0) ss << minutes << "m ";
    ss << seconds << "s";
    return ss.str();
}

void sleepMillis(int ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000);
#endif
}

void sleepMicros(int us) {
#ifdef _WIN32
    Sleep(us / 1000);
#else
    usleep(us);
#endif
}

// ============================================================================================
//                                    MATH FUNCTIONS
// ============================================================================================
double factorial(double n) {
    if (n <= 1) return 1;
    double result = 1;
    for (int i = 2; i <= n; i++) result *= i;
    return result;
}

double fibonacci(double n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    double a = 0, b = 1;
    for (int i = 2; i <= n; i++) {
        double c = a + b;
        a = b;
        b = c;
    }
    return b;
}

bool isPrime(int n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

vector<int> primeFactors(int n) {
    vector<int> factors;
    while (n % 2 == 0) {
        factors.push_back(2);
        n /= 2;
    }
    for (int i = 3; i * i <= n; i += 2) {
        while (n % i == 0) {
            factors.push_back(i);
            n /= i;
        }
    }
    if (n > 2) factors.push_back(n);
    return factors;
}

int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int lcm(int a, int b) {
    return a / gcd(a, b) * b;
}

int digitSum(int n) {
    int sum = 0;
    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }
    return sum;
}

int digitCount(int n) {
    if (n == 0) return 1;
    int count = 0;
    while (n > 0) {
        count++;
        n /= 10;
    }
    return count;
}

bool isPalindrome(const string& s) {
    for (int i = 0; i < (int)s.length() / 2; i++) {
        if (s[i] != s[s.length() - 1 - i]) return false;
    }
    return true;
}

bool isPalindromeNumber(int n) {
    string s = to_string(n);
    return isPalindrome(s);
}

double lerp(double a, double b, double t) {
    return a + (b - a) * t;
}

double clamp(double x, double minVal, double maxVal) {
    if (x < minVal) return minVal;
    if (x > maxVal) return maxVal;
    return x;
}

int clampInt(int x, int minVal, int maxVal) {
    if (x < minVal) return minVal;
    if (x > maxVal) return maxVal;
    return x;
}

double mapRange(double x, double inMin, double inMax, double outMin, double outMax) {
    return outMin + (outMax - outMin) * (x - inMin) / (inMax - inMin);
}

double degToRad(double deg) {
    return deg * 3.14159265358979323846 / 180.0;
}

double radToDeg(double rad) {
    return rad * 180.0 / 3.14159265358979323846;
}

double sinDeg(double deg) {
    return sin(degToRad(deg));
}

double cosDeg(double deg) {
    return cos(degToRad(deg));
}

double tanDeg(double deg) {
    return tan(degToRad(deg));
}

// ============================================================================================
//                                    RANDOM FUNCTIONS
// ============================================================================================
static bool randomSeeded = false;
static random_device rd;
static mt19937 gen(rd());

void seedRandom() {
    if (!randomSeeded) {
        gen.seed(rd());
        randomSeeded = true;
    }
}

int randomInt(int min, int max) {
    seedRandom();
    if (min > max) {
        int temp = min;
        min = max;
        max = temp;
    }
    if (min == max) return min;
    uniform_int_distribution<> dist(min, max);
    return dist(gen);
}

double randomDouble(double min, double max) {
    seedRandom();
    if (min > max) {
        double temp = min;
        min = max;
        max = temp;
    }
    if (min == max) return min;
    uniform_real_distribution<> dist(min, max);
    return dist(gen);
}

bool randomBool() {
    seedRandom();
    uniform_int_distribution<> dist(0, 1);
    return dist(gen) == 1;
}

string randomString(int length) {
    seedRandom();
    static const string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    string result;
    uniform_int_distribution<> dist(0, chars.length() - 1);
    for (int i = 0; i < length; i++) {
        result += chars[dist(gen)];
    }
    return result;
}

// ============================================================================================
//                                    COLOR AND OUTPUT FUNCTIONS
// ============================================================================================
const string COLOR_RESET = "\033[0m";
const string COLOR_BOLD = "\033[1m";
const string COLOR_DIM = "\033[2m";
const string COLOR_ITALIC = "\033[3m";
const string COLOR_UNDERLINE = "\033[4m";
const string COLOR_BLINK = "\033[5m";
const string COLOR_REVERSE = "\033[7m";
const string COLOR_HIDDEN = "\033[8m";
const string COLOR_BLACK = "\033[30m";
const string COLOR_RED = "\033[31m";
const string COLOR_GREEN = "\033[32m";
const string COLOR_YELLOW = "\033[33m";
const string COLOR_BLUE = "\033[34m";
const string COLOR_MAGENTA = "\033[35m";
const string COLOR_CYAN = "\033[36m";
const string COLOR_WHITE = "\033[37m";
const string COLOR_BRIGHT_BLACK = "\033[90m";
const string COLOR_BRIGHT_RED = "\033[91m";
const string COLOR_BRIGHT_GREEN = "\033[92m";
const string COLOR_BRIGHT_YELLOW = "\033[93m";
const string COLOR_BRIGHT_BLUE = "\033[94m";
const string COLOR_BRIGHT_MAGENTA = "\033[95m";
const string COLOR_BRIGHT_CYAN = "\033[96m";
const string COLOR_BRIGHT_WHITE = "\033[97m";
const string BG_BLACK = "\033[40m";
const string BG_RED = "\033[41m";
const string BG_GREEN = "\033[42m";
const string BG_YELLOW = "\033[43m";
const string BG_BLUE = "\033[44m";
const string BG_MAGENTA = "\033[45m";
const string BG_CYAN = "\033[46m";
const string BG_WHITE = "\033[47m";
const string BG_BRIGHT_BLACK = "\033[100m";
const string BG_BRIGHT_RED = "\033[101m";
const string BG_BRIGHT_GREEN = "\033[102m";
const string BG_BRIGHT_YELLOW = "\033[103m";
const string BG_BRIGHT_BLUE = "\033[104m";
const string BG_BRIGHT_MAGENTA = "\033[105m";
const string BG_BRIGHT_CYAN = "\033[106m";
const string BG_BRIGHT_WHITE = "\033[107m";

string colorize(const string& text, const string& color) {
    if (!colorOutput) return text;
    return color + text + COLOR_RESET;
}

string colorizeRed(const string& s) { return colorize(s, COLOR_RED); }
string colorizeGreen(const string& s) { return colorize(s, COLOR_GREEN); }
string colorizeYellow(const string& s) { return colorize(s, COLOR_YELLOW); }
string colorizeBlue(const string& s) { return colorize(s, COLOR_BLUE); }
string colorizeMagenta(const string& s) { return colorize(s, COLOR_MAGENTA); }
string colorizeCyan(const string& s) { return colorize(s, COLOR_CYAN); }
string colorizeWhite(const string& s) { return colorize(s, COLOR_WHITE); }
string colorizeBrightRed(const string& s) { return colorize(s, COLOR_BRIGHT_RED); }
string colorizeBrightGreen(const string& s) { return colorize(s, COLOR_BRIGHT_GREEN); }
string colorizeBrightYellow(const string& s) { return colorize(s, COLOR_BRIGHT_YELLOW); }
string colorizeBrightBlue(const string& s) { return colorize(s, COLOR_BRIGHT_BLUE); }

void printColored(const string& s, const string& color) {
    cout << colorize(s, color);
}

void printError(const string& s) {
    cerr << colorize("ERROR", COLOR_RED);
    if (lineIndex >= 0 && lineIndex < (int)programLines.size()) {
        cerr << " on line " << (lineIndex + 1);
    }
    cerr << ": " << s << endl;
    if (lineIndex >= 0 && lineIndex < (int)programLines.size()) {
        string offendingLine = programLines[lineIndex];
        if (!trim(offendingLine).empty()) {
            cerr << colorize("  >> ", COLOR_DIM) << trim(offendingLine) << endl;
        }
    }
    errorMessages.push_back(s);
    totalErrors++;
}

void printWarning(const string& s) {
    if (warningsMode) {
        cerr << colorize("WARNING: ", COLOR_YELLOW) << s << endl;
        warningMessages.push_back(s);
        totalWarnings++;
    }
}

void printDebug(const string& s) {
    if (debugMode) {
        cout << colorize("DEBUG: ", COLOR_CYAN) << s << endl;
        debugMessages.push_back(s);
    }
}

void printInfo(const string& s) {
    if (!quietMode) {
        cout << colorize("INFO: ", COLOR_GREEN) << s << endl;
    }
}

void printSuccess(const string& s) {
    if (!quietMode) {
        cout << colorize("SUCCESS: ", COLOR_BRIGHT_GREEN) << s << endl;
    }
}

void printTrace(const string& s) {
    if (traceMode) {
        cout << colorize("TRACE: ", COLOR_MAGENTA) << s << endl;
    }
}

// ============================================================================================
//                                    KEYBOARD INPUT FUNCTIONS
// ============================================================================================
char getch_noblock() {
#ifdef _WIN32
    if (_kbhit()) {
        return _getch();
    }
    return 0;
#else
    struct termios oldt, newt;
    char ch = 0;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return ch;
#endif
}

char getch_block() {
#ifdef _WIN32
    return _getch();
#else
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}

string getLine() {
    string input;
    getline(cin, input);
    return input;
}

string getLineWithPrompt(const string& prompt) {
    cout << prompt;
    return getLine();
}

int getKeyCode() {
    char ch = getch_noblock();
    if (ch == 0) return 0;
    return (int)ch;
}

bool isKeyPressed() {
#ifdef _WIN32
    return _kbhit() != 0;
#else
    struct termios oldt, newt;
    int result;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    result = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return result != EOF;
#endif
}

void clearInputBuffer() {
    while (isKeyPressed()) {
        getch_noblock();
    }
}

// ============================================================================================
//                                    SOUND FUNCTIONS
// ============================================================================================
void beep(int frequency = 440, int duration = 200) {
#ifdef _WIN32
    Beep(frequency, duration);
#else
    cout << '\a' << flush;
#endif
}

void playTone(int frequency, int duration) {
    beep(frequency, duration);
}

void playNote(int note, int octave = 4, int duration = 200) {
    static const int notes[] = {261, 293, 329, 349, 392, 440, 493};
    if (note >= 0 && note < 7) {
        int freq = notes[note] * (int)pow(2, octave - 4);
        playTone(freq, duration);
    }
}

// ============================================================================================
//                                    GRAPHICS FUNCTIONS
// ============================================================================================
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void gotoxy(int x, int y) {
#ifdef _WIN32
    COORD coord;
    coord.X = (SHORT)x;
    coord.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
#else
    cout << "\033[" << y << ";" << x << "H";
#endif
}

void setColor(int color) {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
#else
    cout << "\033[1;" << (30 + color % 8) << "m";
#endif
}

void setBackgroundColor(int color) {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, (color % 8) << 4);
#else
    cout << "\033[4" << (color % 8) << "m";
#endif
}

void setCursorVisible(bool visible) {
#ifdef _WIN32
    CONSOLE_CURSOR_INFO info;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
    info.bVisible = visible;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
#else
    cout << (visible ? "\033[?25h" : "\033[?25l");
#endif
}

void setWindowTitle(const string& title) {
#ifdef _WIN32
    SetConsoleTitle(title.c_str());
#else
    cout << "\033]0;" << title << "\007";
#endif
}

int getConsoleWidth() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    return csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return w.ws_col;
#endif
}

int getConsoleHeight() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return w.ws_row;
#endif
}

void drawBox(int x, int y, int w, int h) {
    gotoxy(x, y);
    cout << "+";
    for (int i = 0; i < w - 2; i++) cout << "-";
    cout << "+";
    for (int i = 1; i < h - 1; i++) {
        gotoxy(x, y + i);
        cout << "|";
        gotoxy(x + w - 1, y + i);
        cout << "|";
    }
    gotoxy(x, y + h - 1);
    cout << "+";
    for (int i = 0; i < w - 2; i++) cout << "-";
    cout << "+";
}

void drawLine(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1, sy = y1 < y2 ? 1 : -1;
    int err = dx - dy;
    
    while (true) {
        gotoxy(x1, y1);
        cout << "*";
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx) { err += dx; y1 += sy; }
    }
}

void drawCircle(int cx, int cy, int r) {
    int x = r, y = 0;
    int err = 0;
    while (x >= y) {
        gotoxy(cx + x, cy - y); cout << "*";
        gotoxy(cx + y, cy - x); cout << "*";
        gotoxy(cx - y, cy - x); cout << "*";
        gotoxy(cx - x, cy - y); cout << "*";
        gotoxy(cx - x, cy + y); cout << "*";
        gotoxy(cx - y, cy + x); cout << "*";
        gotoxy(cx + y, cy + x); cout << "*";
        gotoxy(cx + x, cy + y); cout << "*";
        if (err <= 0) {
            y += 1;
            err += 2 * y + 1;
        }
        if (err > 0) {
            x -= 1;
            err -= 2 * x + 1;
        }
    }
}

// ============================================================================================
//                                    FILE OPERATIONS
// ============================================================================================
bool fileExists(const string& filename) {
    ifstream file(filename.c_str());
    return file.good();
}

bool isDirectory(const string& path) {
#ifdef _WIN32
    DWORD attr = GetFileAttributes(path.c_str());
    return (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY));
#else
    struct stat st;
    if (stat(path.c_str(), &st) != 0) return false;
    return S_ISDIR(st.st_mode);
#endif
}

long long fileSize(const string& filename) {
    ifstream file(filename.c_str(), ios::binary | ios::ate);
    return file.tellg();
}

string readFile(const string& filename) {
    ifstream file(filename.c_str());
    if (!file) return "";
    stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

bool writeFile(const string& filename, const string& content) {
    ofstream file(filename.c_str());
    if (!file) return false;
    file << content;
    return true;
}

bool appendFile(const string& filename, const string& content) {
    ofstream file(filename.c_str(), ios::app);
    if (!file) return false;
    file << content;
    return true;
}

bool deleteFile(const string& filename) {
    return remove(filename.c_str()) == 0;
}

bool copyFile(const string& src, const string& dst) {
    ifstream srcFile(src.c_str(), ios::binary);
    ofstream dstFile(dst.c_str(), ios::binary);
    if (!srcFile || !dstFile) return false;
    dstFile << srcFile.rdbuf();
    return true;
}

bool moveFile(const string& src, const string& dst) {
    return rename(src.c_str(), dst.c_str()) == 0;
}

string getFileExtension(const string& filename) {
    size_t pos = filename.rfind('.');
    if (pos != string::npos) return filename.substr(pos + 1);
    return "";
}

string getFileName(const string& path) {
    size_t pos = path.find_last_of("/\\");
    if (pos != string::npos) return path.substr(pos + 1);
    return path;
}

string getDirectory(const string& path) {
    size_t pos = path.find_last_of("/\\");
    if (pos != string::npos) return path.substr(0, pos);
    return "";
}

string getCurrentDirectory() {
    char buffer[4096];
#ifdef _WIN32
    if (GetCurrentDirectory(4096, buffer)) return string(buffer);
#else
    if (getcwd(buffer, 4096)) return string(buffer);
#endif
    return "";
}

bool changeDirectory(const string& path) {
#ifdef _WIN32
    return SetCurrentDirectory(path.c_str()) != 0;
#else
    return chdir(path.c_str()) == 0;
#endif
}

bool createDirectory(const string& path) {
#ifdef _WIN32
    return CreateDirectory(path.c_str(), NULL) != 0;
#else
    return mkdir(path.c_str(), 0777) == 0;
#endif
}

vector<string> listFiles(const string& path) {
    vector<string> files;
#ifdef _WIN32
    string searchPath = path + "\\*";
    WIN32_FIND_DATA findData;
    HANDLE findHandle = FindFirstFile(searchPath.c_str(), &findData);
    if (findHandle != INVALID_HANDLE_VALUE) {
        do {
            if (strcmp(findData.cFileName, ".") != 0 && strcmp(findData.cFileName, "..") != 0) {
                files.push_back(findData.cFileName);
            }
        } while (FindNextFile(findHandle, &findData));
        FindClose(findHandle);
    }
#else
    DIR* dir = opendir(path.c_str());
    if (dir) {
        struct dirent* entry;
        while ((entry = readdir(dir)) != NULL) {
            if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
                files.push_back(entry->d_name);
            }
        }
        closedir(dir);
    }
#endif
    return files;
}

// ============================================================================================
//                                    SORTING AND SEARCHING ALGORITHMS
// ============================================================================================
template<typename T>
void bubbleSort(vector<T>& arr) {
    for (int i = 0; i < (int)arr.size() - 1; i++) {
        for (int j = 0; j < (int)arr.size() - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

template<typename T>
void selectionSort(vector<T>& arr) {
    for (int i = 0; i < (int)arr.size() - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < (int)arr.size(); j++) {
            if (arr[j] < arr[minIdx]) minIdx = j;
        }
        swap(arr[i], arr[minIdx]);
    }
}

template<typename T>
void insertionSort(vector<T>& arr) {
    for (int i = 1; i < (int)arr.size(); i++) {
        T key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

template<typename T>
void quickSort(vector<T>& arr, int low, int high) {
    if (low < high) {
        T pivot = arr[high];
        int i = low - 1;
        for (int j = low; j < high; j++) {
            if (arr[j] <= pivot) {
                i++;
                swap(arr[i], arr[j]);
            }
        }
        swap(arr[i + 1], arr[high]);
        int pi = i + 1;
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

template<typename T>
void mergeSort(vector<T>& arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        vector<T> temp;
        int i = l, j = m + 1;
        while (i <= m && j <= r) {
            if (arr[i] <= arr[j]) temp.push_back(arr[i++]);
            else temp.push_back(arr[j++]);
        }
        while (i <= m) temp.push_back(arr[i++]);
        while (j <= r) temp.push_back(arr[j++]);
        for (int k = 0; k < (int)temp.size(); k++) {
            arr[l + k] = temp[k];
        }
    }
}

template<typename T>
int linearSearch(const vector<T>& arr, const T& target) {
    for (int i = 0; i < (int)arr.size(); i++) {
        if (arr[i] == target) return i;
    }
    return -1;
}

template<typename T>
int binarySearch(const vector<T>& arr, const T& target) {
    int left = 0, right = (int)arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

// ============================================================================================
//                                    BUILT-IN FUNCTIONS - PRINT (FIXED)
// ============================================================================================
double evaluateExpression(string expr); // forward decl: used below for array index parsing

string getValueAsString(const string& arg) {
    // Check for string literal
    if (arg[0] == '"' && arg[arg.length()-1] == '"') {
        return unescapeString(arg.substr(1, arg.length()-2));
    }
    // Check for char literal
    if (arg[0] == '\'' && arg[arg.length()-1] == '\'') {
        return string(1, arg[1]);
    }
    // Check for array indexing FIRST, e.g. "a[0]" -- must come before
    // the plain-variable checks so that "nums[0]" is not matched as "nums".
    {
        size_t arrPos = arg.find('[');
        if (arrPos != string::npos && arg[arg.length()-1] == ']') {
            string arrName = trim(arg.substr(0, arrPos));
            string indexStr = arg.substr(arrPos + 1, arg.length() - arrPos - 2);
            int index = (int)evaluateExpression(indexStr);
            if (intArrays.count(arrName) && index >= 0 && index < (int)intArrays[arrName].size()) {
                return to_string(intArrays[arrName][index]);
            }
            if (doubleArrays.count(arrName) && index >= 0 && index < (int)doubleArrays[arrName].size()) {
                ostringstream oss;
                oss << doubleArrays[arrName][index];
                return oss.str();
            }
            if (strArrays.count(arrName) && index >= 0 && index < (int)strArrays[arrName].size()) {
                return strArrays[arrName][index];
            }
        }
    }
    // Check in variables
    if (strVars.count(arg)) {
        return strVars[arg];
    }
    if (intVars.count(arg)) {
        return to_string(intVars[arg]);
    }
    if (doubleVars.count(arg)) {
        return to_string(doubleVars[arg]);
    }
    if (boolVars.count(arg)) {
        return boolVars[arg] ? "true" : "false";
    }
    // Check arrays (whole-array display, e.g. println arr)
    if (intArrays.count(arg)) {
        string result = "[";
        for (int i = 0; i < (int)intArrays[arg].size(); i++) {
            if (i > 0) result += ", ";
            result += to_string(intArrays[arg][i]);
        }
        result += "]";
        return result;
    }
    if (strArrays.count(arg)) {
        string result = "[";
        for (int i = 0; i < (int)strArrays[arg].size(); i++) {
            if (i > 0) result += ", ";
            result += "\"" + strArrays[arg][i] + "\"";
        }
        result += "]";
        return result;
    }
    if (doubleArrays.count(arg)) {
        string result = "[";
        for (int i = 0; i < (int)doubleArrays[arg].size(); i++) {
            if (i > 0) result += ", ";
            result += to_string(doubleArrays[arg][i]);
        }
        result += "]";
        return result;
    }
    // Check for number
    if (isNumber(arg)) {
        return arg;
    }
    // Check for boolean
    if (isBoolean(arg)) {
        return arg;
    }
    // Handle string concatenation with + (e.g. "Total: " + total)
    {
        size_t plusPos = arg.find('+');
        if (plusPos != string::npos) {
            string left = trim(arg.substr(0, plusPos));
            string right = trim(arg.substr(plusPos + 1));
            // Check if at least one side is a string literal or string variable
            bool leftIsStr = (left.length() >= 2 && left[0] == '"' && left[left.length()-1] == '"') || strVars.count(left);
            bool rightIsStr = (right.length() >= 2 && right[0] == '"' && right[right.length()-1] == '"') || strVars.count(right);
            if (leftIsStr || rightIsStr) {
                string lstr = getValueAsString(left);
                string rstr = getValueAsString(right);
                return lstr + rstr;
            }
        }
    }
    // Default
    return arg;
}

// Forward declaration: evaluateExpression is defined further down in this file,
// but print/println (below) need to call it to fix the "println 2+3" bug.
double evaluateExpression(string expr);

// Forward declaration: evaluateCondition (also defined further down) is needed so that
// print/println can evaluate comparisons like "println 5==5" and print true/false.
bool evaluateCondition(const string& expr);

// Detects a single print/println token that is a comparison expression
// (e.g. "5==5", "5!=5", "5>2", "2<1", "5>=5", "4<=2") so it can be printed as true/false.
bool looksLikeComparisonExpr(const string& tok) {
    if (tok.empty()) return false;
    if (tok[0] == '"' || tok[0] == '\'') return false; // string/char literal
    return tok.find("==") != string::npos || tok.find("!=") != string::npos ||
           tok.find("<=") != string::npos || tok.find(">=") != string::npos ||
           tok.find('<') != string::npos  || tok.find('>') != string::npos;
}

// Decides whether a single print/println token should be evaluated as an arithmetic
// expression (e.g. "2+3", "a+5", "(a+2)*10") instead of being printed as literal text.
// Quoted strings, plain variables, and plain numbers are left untouched so that
// existing behavior (string output, interpolation, variable printing) is not affected.
bool looksLikeArithmeticExpr(const string& tok) {
    if (tok.empty()) return false;
    if (tok[0] == '"' || tok[0] == '\'') return false;          // string/char literal
    if (isNumber(tok)) return false;                             // plain number literal
    if (intVars.count(tok) || doubleVars.count(tok) ||
        strVars.count(tok) || boolVars.count(tok)) return false; // plain variable name
    for (size_t i = 0; i < tok.length(); i++) {
        char c = tok[i];
        if (c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^' || c == '(') return true;
    }
    return false;
}

// evaluateExpression only tokenizes on whitespace (e.g. it understands "2 + 3" but not
// "2+3"), and only unwraps parentheses that wrap the *entire* expression. This helper
// (used only by print/println) resolves parentheses recursively and inserts spaces
// around operators -- without touching evaluateExpression itself -- so compact
// expressions like "2+3" and "(a+2)*10" evaluate correctly.
double evalExprForPrint(string tok) {
    // Resolve parentheses innermost-first by evaluating their contents and
    // substituting the numeric result back into the token.
    while (true) {
        size_t openPos = tok.find('(');
        if (openPos == string::npos) break;
        int depth = 0;
        size_t closePos = string::npos;
        for (size_t i = openPos; i < tok.length(); i++) {
            if (tok[i] == '(') depth++;
            else if (tok[i] == ')') { depth--; if (depth == 0) { closePos = i; break; } }
        }
        if (closePos == string::npos) break; // unmatched paren, give up gracefully
        string inner = tok.substr(openPos + 1, closePos - openPos - 1);
        double innerVal = evalExprForPrint(inner);
        string innerStr = (innerVal == (long long)innerVal)
                           ? to_string((long long)innerVal) : to_string(innerVal);
        tok = tok.substr(0, openPos) + innerStr + tok.substr(closePos + 1);
    }
    // Insert spaces around binary operators so evaluateExpression can tokenize them,
    // while keeping a leading/unary minus attached to its number (e.g. "-5").
    string spaced;
    for (size_t i = 0; i < tok.length(); i++) {
        char c = tok[i];
        if (c == '+' || c == '*' || c == '/' || c == '%' || c == '^') {
            spaced += ' '; spaced += c; spaced += ' ';
        } else if (c == '-') {
            bool unary = spaced.empty();
            if (!unary) {
                string t = trim(spaced);
                if (!t.empty()) {
                    char last = t[t.length() - 1];
                    if (last == '+' || last == '-' || last == '*' || last == '/' || last == '%') unary = true;
                }
            }
            if (unary) spaced += c;
            else { spaced += ' '; spaced += c; spaced += ' '; }
        } else {
            spaced += c;
        }
    }
    return evaluateExpression(spaced);
}

void builtin_print(vector<string> args) {
    for (int i = 0; i < (int)args.size(); i++) {
        if (i > 0) cout << " ";
        const string& tok = args[i];
        if (looksLikeComparisonExpr(tok)) {
            cout << (evaluateCondition(tok) ? "true" : "false");
        } else if (looksLikeArithmeticExpr(tok)) {
            double result = evalExprForPrint(tok);
            if (result == (long long)result) {
                cout << (long long)result;
            } else {
                cout << result;
            }
        } else {
            cout << getValueAsString(tok);
        }
    }
}

void builtin_println(vector<string> args) {
    builtin_print(args);
    cout << endl;
}

void builtin_print_nl(vector<string> args) {
    builtin_print(args);
}

void builtin_print_hex(vector<string> args) {
    if (args.size() > 0) {
        int val = parseInt(getValueAsString(args[0]));
        cout << hex << val << dec;
    }
}

void builtin_print_bin(vector<string> args) {
    if (args.size() > 0) {
        int val = parseInt(getValueAsString(args[0]));
        string result;
        if (val == 0) result = "0";
        while (val > 0) {
            result = (char)('0' + val % 2) + result;
            val /= 2;
        }
        cout << result;
    }
}

void builtin_print_oct(vector<string> args) {
    if (args.size() > 0) {
        int val = parseInt(getValueAsString(args[0]));
        cout << oct << val << dec;
    }
}

void builtin_print_float(vector<string> args) {
    if (args.size() > 0) {
        double val = parseDouble(getValueAsString(args[0]));
        cout << fixed << setprecision(2) << val;
    }
}

void builtin_print_table(vector<string> args) {
    if (args.size() > 0) {
        int cols = parseInt(args[0]);
        int width = 10;
        if (args.size() > 1) width = parseInt(args[1]);
        
        for (int i = 0; i < cols; i++) {
            cout << "+" << string(width, '-');
        }
        cout << "+" << endl;
        
        for (int row = 0; row < 5; row++) {
            for (int col = 0; col < cols; col++) {
                cout << "|" << padCenter(to_string(row * cols + col), width);
            }
            cout << "|" << endl;
        }
        
        for (int i = 0; i < cols; i++) {
            cout << "+" << string(width, '-');
        }
        cout << "+" << endl;
    }
}

// ============================================================================================
//                                    BUILT-IN FUNCTIONS - INPUT (FIXED)
// ============================================================================================
void builtin_input(vector<string> args) {
    if (!args.empty()) {
        cout << getValueAsString(args[0]);
    }
    string val;
    getline(cin, val);
    val = trim(val);
    
    // Store in all variable types
    strVars["input"] = val;
    strVars["input_str"] = val;
    
    if (isInteger(val)) {
        intVars["input"] = parseInt(val);
        intVars["input_int"] = parseInt(val);
        doubleVars["input"] = parseDouble(val);
        doubleVars["input_float"] = parseDouble(val);
        boolVars["input"] = parseInt(val) != 0;
    } else if (isNumber(val)) {
        doubleVars["input"] = parseDouble(val);
        doubleVars["input_float"] = parseDouble(val);
        intVars["input"] = (int)parseDouble(val);
        intVars["input_int"] = (int)parseDouble(val);
        boolVars["input"] = parseDouble(val) != 0;
    } else if (isBoolean(val)) {
        boolVars["input"] = (val == "true" || val == "TRUE" || val == "yes");
        intVars["input"] = boolVars["input"] ? 1 : 0;
        intVars["input_int"] = boolVars["input"] ? 1 : 0;
        doubleVars["input"] = boolVars["input"] ? 1.0 : 0.0;
        doubleVars["input_float"] = boolVars["input"] ? 1.0 : 0.0;
    } else {
        intVars["input"] = 0;
        intVars["input_int"] = 0;
        doubleVars["input"] = 0.0;
        doubleVars["input_float"] = 0.0;
        boolVars["input"] = false;
    }
}

void builtin_input_int(vector<string> args) {
    if (!args.empty()) {
        cout << getValueAsString(args[0]);
    }
    int val;
    cin >> val;
    cin.ignore();
    intVars["input"] = val;
    intVars["input_int"] = val;
    doubleVars["input"] = val;
    doubleVars["input_float"] = val;
    boolVars["input"] = val != 0;
    strVars["input"] = to_string(val);
    strVars["input_str"] = to_string(val);
}

void builtin_input_str(vector<string> args) {
    if (!args.empty()) {
        cout << getValueAsString(args[0]);
    }
    string val;
    getline(cin, val);
    strVars["input"] = val;
    strVars["input_str"] = val;
    intVars["input"] = 0;
    intVars["input_int"] = 0;
    doubleVars["input"] = 0.0;
    doubleVars["input_float"] = 0.0;
    boolVars["input"] = false;
}

void builtin_input_char(vector<string> args) {
    if (!args.empty()) {
        cout << getValueAsString(args[0]);
    }
    char ch = getch_block();
    intVars["input"] = ch;
    intVars["input_int"] = ch;
    strVars["input"] = string(1, ch);
    strVars["input_str"] = string(1, ch);
    doubleVars["input"] = ch;
    doubleVars["input_float"] = ch;
    boolVars["input"] = ch != 0;
}

void builtin_input_bool(vector<string> args) {
    if (!args.empty()) {
        cout << getValueAsString(args[0]);
    }
    string val;
    getline(cin, val);
    val = trim(val);
    boolVars["input"] = (val == "true" || val == "TRUE" || val == "yes" || val == "1");
    intVars["input"] = boolVars["input"] ? 1 : 0;
    intVars["input_int"] = boolVars["input"] ? 1 : 0;
    strVars["input"] = val;
    strVars["input_str"] = val;
    doubleVars["input"] = boolVars["input"] ? 1.0 : 0.0;
    doubleVars["input_float"] = boolVars["input"] ? 1.0 : 0.0;
}

// ============================================================================================
//                                    BUILT-IN FUNCTIONS - SYSTEM
// ============================================================================================
void builtin_clear(vector<string> args) {
    clearScreen();
}

void builtin_rand(vector<string> args) {
    seedRandom();
    int result;
    if (args.size() > 0) {
        int maxVal = parseInt(getValueAsString(args[0]));
        if (maxVal > 0) {
            result = randomInt(0, maxVal - 1);
        } else {
            result = 0;
        }
    } else {
        result = randomInt(0, RAND_MAX);
    }
    intVars["random"] = result;
    intVars["rand_result"] = result;
    doubleVars["random"] = result;
    doubleVars["rand_result"] = result;
    strVars["random"] = to_string(result);
    strVars["rand_result"] = to_string(result);
}

void builtin_randrange(vector<string> args) {
    seedRandom();
    if (args.size() >= 2) {
        int minVal = parseInt(getValueAsString(args[0]));
        int maxVal = parseInt(getValueAsString(args[1]));
        int result;
        
        // Ensure min <= max
        if (minVal > maxVal) {
            int temp = minVal;
            minVal = maxVal;
            maxVal = temp;
        }
        
        // Generate number in [minVal, maxVal] - inclusive of both
        if (minVal < maxVal) {
            result = randomInt(minVal, maxVal);
        } else {
            result = minVal;
        }
        
        intVars["random"] = result;
        intVars["rand_result"] = result;
        doubleVars["random"] = result;
        doubleVars["rand_result"] = result;
        strVars["random"] = to_string(result);
        strVars["rand_result"] = to_string(result);
    }
}

void builtin_rand_float(vector<string> args) {
    seedRandom();
    double result;
    if (args.size() >= 2) {
        double minVal = parseDouble(getValueAsString(args[0]));
        double maxVal = parseDouble(getValueAsString(args[1]));
        if (minVal < maxVal) {
            result = randomDouble(minVal, maxVal);
        } else {
            result = minVal;
        }
        doubleVars["random"] = result;
        doubleVars["rand_result"] = result;
        intVars["random"] = (int)result;
        intVars["rand_result"] = (int)result;
        strVars["random"] = to_string(result);
        strVars["rand_result"] = to_string(result);
    }
}

void builtin_rand_str(vector<string> args) {
    if (args.size() > 0) {
        int length = parseInt(getValueAsString(args[0]));
        string result = randomString(length);
        strVars["random"] = result;
        strVars["rand_result"] = result;
        intVars["random"] = 0;
        intVars["rand_result"] = 0;
        doubleVars["random"] = 0.0;
        doubleVars["rand_result"] = 0.0;
    }
}

void builtin_rand_choice(vector<string> args) {
    if (args.size() > 0) {
        string list = getValueAsString(args[0]);
        vector<string> items = splitString(list, ",");
        if (!items.empty()) {
            int idx = randomInt(0, items.size() - 1);
            strVars["random"] = items[idx];
            strVars["rand_result"] = items[idx];
            intVars["random"] = idx;
            intVars["rand_result"] = idx;
            doubleVars["random"] = idx;
            doubleVars["rand_result"] = idx;
        }
    }
}

void builtin_sleep(vector<string> args) {
    if (args.size() > 0) {
        int ms = parseInt(getValueAsString(args[0]));
        sleepMillis(ms);
    }
}

void builtin_sleep_sec(vector<string> args) {
    if (args.size() > 0) {
        int sec = parseInt(getValueAsString(args[0]));
        sleepMillis(sec * 1000);
    }
}

void builtin_gotoxy(vector<string> args) {
    if (args.size() >= 2) {
        int x = parseInt(getValueAsString(args[0]));
        int y = parseInt(getValueAsString(args[1]));
        gotoxy(x, y);
    }
}

void builtin_color(vector<string> args) {
    if (args.size() > 0) {
        int color = parseInt(getValueAsString(args[0]));
        setColor(color);
    }
}

void builtin_key(vector<string> args) {
    char ch = getch_noblock();
    intVars["key"] = (ch == 0) ? 0 : ch;
    strVars["key"] = (ch == 0) ? "" : string(1, ch);
}

void builtin_key_wait(vector<string> args) {
    char ch = getch_block();
    intVars["key"] = ch;
    strVars["key"] = string(1, ch);
}

void builtin_beep(vector<string> args) {
    int freq = 440, duration = 200;
    if (args.size() > 0) freq = parseInt(getValueAsString(args[0]));
    if (args.size() > 1) duration = parseInt(getValueAsString(args[1]));
    beep(freq, duration);
}

void builtin_exit(vector<string> args) {
    exit(0);
}

// ============================================================================================
//                                    BUILT-IN FUNCTIONS - STRINGS
// ============================================================================================
void builtin_str_len(vector<string> args) {
    if (args.size() >= 1) {
        string val = getValueAsString(args[0]);
        intVars["len"] = (int)val.length();
        doubleVars["len"] = (int)val.length();
    }
}

void builtin_str_substr(vector<string> args) {
    if (args.size() >= 3) {
        string val = getValueAsString(args[0]);
        int start = parseInt(getValueAsString(args[1]));
        int length = parseInt(getValueAsString(args[2]));
        strVars["substr"] = substring(val, start, length);
    }
}

void builtin_str_replace(vector<string> args) {
    if (args.size() >= 3) {
        string val = getValueAsString(args[0]);
        string from = getValueAsString(args[1]);
        string to = getValueAsString(args[2]);
        strVars["replace"] = replaceAll(val, from, to);
    }
}

void builtin_str_contains(vector<string> args) {
    if (args.size() >= 2) {
        string val = getValueAsString(args[0]);
        string sub = getValueAsString(args[1]);
        bool result = contains(val, sub);
        intVars["contains"] = result ? 1 : 0;
        boolVars["contains"] = result;
    }
}

void builtin_str_find(vector<string> args) {
    if (args.size() >= 2) {
        string val = getValueAsString(args[0]);
        string sub = getValueAsString(args[1]);
        size_t pos = val.find(sub);
        intVars["find"] = (pos == string::npos) ? -1 : (int)pos;
    }
}

void builtin_str_starts_with(vector<string> args) {
    if (args.size() >= 2) {
        string val = getValueAsString(args[0]);
        string prefix = getValueAsString(args[1]);
        bool result = startsWith(val, prefix);
        boolVars["starts_with"] = result;
        intVars["starts_with"] = result ? 1 : 0;
    }
}

void builtin_str_ends_with(vector<string> args) {
    if (args.size() >= 2) {
        string val = getValueAsString(args[0]);
        string suffix = getValueAsString(args[1]);
        bool result = endsWith(val, suffix);
        boolVars["ends_with"] = result;
        intVars["ends_with"] = result ? 1 : 0;
    }
}

void builtin_str_trim(vector<string> args) {
    if (args.size() >= 1) {
        string val = getValueAsString(args[0]);
        strVars["trim"] = trim(val);
    }
}

void builtin_str_upper(vector<string> args) {
    if (args.size() >= 1) {
        string val = getValueAsString(args[0]);
        strVars["upper"] = toUpper(val);
    }
}

void builtin_str_lower(vector<string> args) {
    if (args.size() >= 1) {
        string val = getValueAsString(args[0]);
        strVars["lower"] = toLower(val);
    }
}

void builtin_str_capitalize(vector<string> args) {
    if (args.size() >= 1) {
        string val = getValueAsString(args[0]);
        strVars["capitalize"] = capitalize(val);
    }
}

void builtin_str_repeat(vector<string> args) {
    if (args.size() >= 2) {
        string val = getValueAsString(args[0]);
        int count = parseInt(getValueAsString(args[1]));
        strVars["repeat"] = repeat(val, count);
    }
}

void builtin_str_split(vector<string> args) {
    if (args.size() >= 2) {
        string val = getValueAsString(args[0]);
        string delim = getValueAsString(args[1]);
        vector<string> parts = splitString(val, delim);
        strArrays["split"] = parts;
        intVars["split_size"] = (int)parts.size();
    }
}

void builtin_str_join(vector<string> args) {
    if (args.size() >= 2) {
        string arrName = args[0];
        string delim = getValueAsString(args[1]);
        if (strArrays.count(arrName)) {
            strVars["join"] = join(strArrays[arrName], delim);
        } else if (intArrays.count(arrName)) {
            vector<string> temp;
            for (int i = 0; i < (int)intArrays[arrName].size(); i++) {
                temp.push_back(to_string(intArrays[arrName][i]));
            }
            strVars["join"] = join(temp, delim);
        } else if (doubleArrays.count(arrName)) {
            vector<string> temp;
            for (int i = 0; i < (int)doubleArrays[arrName].size(); i++) {
                temp.push_back(to_string(doubleArrays[arrName][i]));
            }
            strVars["join"] = join(temp, delim);
        }
    }
}

void builtin_len(vector<string> args) {
    if (args.size() >= 1) {
        string var = args[0];
        if (strVars.count(var)) {
            intVars["len"] = (int)strVars[var].length();
            doubleVars["len"] = (double)strVars[var].length();
        } else if (intArrays.count(var)) {
            intVars["len"] = (int)intArrays[var].size();
            doubleVars["len"] = (double)intArrays[var].size();
        } else if (strArrays.count(var)) {
            intVars["len"] = (int)strArrays[var].size();
            doubleVars["len"] = (double)strArrays[var].size();
        } else if (doubleArrays.count(var)) {
            intVars["len"] = (int)doubleArrays[var].size();
            doubleVars["len"] = (double)doubleArrays[var].size();
        } else {
            intVars["len"] = 0;
            doubleVars["len"] = 0.0;
        }
    }
}

// ============================================================================================
//                                    BUILT-IN FUNCTIONS - MATH
// ============================================================================================
void builtin_math_sin(vector<string> args) {
    if (args.size() >= 1) {
        double x = parseDouble(getValueAsString(args[0]));
        doubleVars["sin"] = sin(x);
        intVars["sin"] = (int)(sin(x) * 1000);
    }
}

void builtin_math_cos(vector<string> args) {
    if (args.size() >= 1) {
        double x = parseDouble(getValueAsString(args[0]));
        doubleVars["cos"] = cos(x);
        intVars["cos"] = (int)(cos(x) * 1000);
    }
}

void builtin_math_tan(vector<string> args) {
    if (args.size() >= 1) {
        double x = parseDouble(getValueAsString(args[0]));
        doubleVars["tan"] = tan(x);
        intVars["tan"] = (int)(tan(x) * 1000);
    }
}

void builtin_math_sin_deg(vector<string> args) {
    if (args.size() >= 1) {
        double deg = parseDouble(getValueAsString(args[0]));
        doubleVars["sin"] = sinDeg(deg);
        intVars["sin"] = (int)(sinDeg(deg) * 1000);
    }
}

void builtin_math_cos_deg(vector<string> args) {
    if (args.size() >= 1) {
        double deg = parseDouble(getValueAsString(args[0]));
        doubleVars["cos"] = cosDeg(deg);
        intVars["cos"] = (int)(cosDeg(deg) * 1000);
    }
}

void builtin_math_tan_deg(vector<string> args) {
    if (args.size() >= 1) {
        double deg = parseDouble(getValueAsString(args[0]));
        doubleVars["tan"] = tanDeg(deg);
        intVars["tan"] = (int)(tanDeg(deg) * 1000);
    }
}

void builtin_math_sqrt(vector<string> args) {
    if (args.size() >= 1) {
        double x = parseDouble(getValueAsString(args[0]));
        doubleVars["sqrt"] = sqrt(x);
        intVars["sqrt"] = (int)sqrt(x);
    }
}

void builtin_math_pow(vector<string> args) {
    if (args.size() >= 2) {
        double x = parseDouble(getValueAsString(args[0]));
        double y = parseDouble(getValueAsString(args[1]));
        doubleVars["pow"] = pow(x, y);
        intVars["pow"] = (int)pow(x, y);
    }
}

void builtin_math_abs(vector<string> args) {
    if (args.size() >= 1) {
        double x = parseDouble(getValueAsString(args[0]));
        doubleVars["abs"] = abs(x);
        intVars["abs"] = (int)abs(x);
    }
}

void builtin_math_min(vector<string> args) {
    if (args.size() >= 2) {
        double a = parseDouble(getValueAsString(args[0]));
        double b = parseDouble(getValueAsString(args[1]));
        doubleVars["min"] = (a < b) ? a : b;
        intVars["min"] = (int)doubleVars["min"];
    }
}

void builtin_math_max(vector<string> args) {
    if (args.size() >= 2) {
        double a = parseDouble(getValueAsString(args[0]));
        double b = parseDouble(getValueAsString(args[1]));
        doubleVars["max"] = (a > b) ? a : b;
        intVars["max"] = (int)doubleVars["max"];
    }
}

void builtin_math_clamp(vector<string> args) {
    if (args.size() >= 3) {
        double x = parseDouble(getValueAsString(args[0]));
        double minVal = parseDouble(getValueAsString(args[1]));
        double maxVal = parseDouble(getValueAsString(args[2]));
        doubleVars["clamp"] = clamp(x, minVal, maxVal);
        intVars["clamp"] = (int)doubleVars["clamp"];
    }
}

void builtin_math_gcd(vector<string> args) {
    if (args.size() >= 2) {
        int a = parseInt(getValueAsString(args[0]));
        int b = parseInt(getValueAsString(args[1]));
        intVars["gcd"] = gcd(a, b);
        doubleVars["gcd"] = intVars["gcd"];
    }
}

void builtin_math_lcm(vector<string> args) {
    if (args.size() >= 2) {
        int a = parseInt(getValueAsString(args[0]));
        int b = parseInt(getValueAsString(args[1]));
        intVars["lcm"] = lcm(a, b);
        doubleVars["lcm"] = intVars["lcm"];
    }
}

void builtin_math_factorial(vector<string> args) {
    if (args.size() >= 1) {
        int n = parseInt(getValueAsString(args[0]));
        if (n >= 0 && n <= 20) {
            intVars["factorial"] = (int)factorial(n);
            doubleVars["factorial"] = factorial(n);
        }
    }
}

void builtin_math_fibonacci(vector<string> args) {
    if (args.size() >= 1) {
        int n = parseInt(getValueAsString(args[0]));
        if (n >= 0 && n <= 40) {
            intVars["fibonacci"] = (int)fibonacci(n);
            doubleVars["fibonacci"] = fibonacci(n);
        }
    }
}

void builtin_math_is_prime(vector<string> args) {
    if (args.size() >= 1) {
        int n = parseInt(getValueAsString(args[0]));
        boolVars["is_prime"] = isPrime(n);
        intVars["is_prime"] = isPrime(n) ? 1 : 0;
        doubleVars["is_prime"] = isPrime(n) ? 1.0 : 0.0;
    }
}

void builtin_math_lerp(vector<string> args) {
    if (args.size() >= 3) {
        double a = parseDouble(getValueAsString(args[0]));
        double b = parseDouble(getValueAsString(args[1]));
        double t = parseDouble(getValueAsString(args[2]));
        doubleVars["lerp"] = lerp(a, b, t);
        intVars["lerp"] = (int)doubleVars["lerp"];
    }
}

void builtin_math_floor(vector<string> args) {
    if (args.size() >= 1) {
        double x = parseDouble(getValueAsString(args[0]));
        doubleVars["floor"] = std::floor(x);
        intVars["floor"] = (int)std::floor(x);
    }
}

void builtin_math_ceil(vector<string> args) {
    if (args.size() >= 1) {
        double x = parseDouble(getValueAsString(args[0]));
        doubleVars["ceil"] = std::ceil(x);
        intVars["ceil"] = (int)std::ceil(x);
    }
}

void builtin_math_round(vector<string> args) {
    if (args.size() >= 1) {
        double x = parseDouble(getValueAsString(args[0]));
        doubleVars["round"] = std::round(x);
        intVars["round"] = (int)std::round(x);
    }
}

// ============================================================================================
//                                    BUILT-IN FUNCTIONS - ARRAYS
// ============================================================================================
void builtin_array_push(vector<string> args) {
    if (args.size() >= 2) {
        string arrName = args[0];
        int value = parseInt(getValueAsString(args[1]));
        intArrays[arrName].push_back(value);
    }
}

void builtin_array_push_str(vector<string> args) {
    if (args.size() >= 2) {
        string arrName = args[0];
        string value = getValueAsString(args[1]);
        strArrays[arrName].push_back(value);
    }
}

void builtin_array_push_float(vector<string> args) {
    if (args.size() >= 2) {
        string arrName = args[0];
        double value = parseDouble(getValueAsString(args[1]));
        doubleArrays[arrName].push_back(value);
    }
}

void builtin_array_pop(vector<string> args) {
    if (args.size() >= 1) {
        string arrName = args[0];
        if (intArrays.count(arrName) && !intArrays[arrName].empty()) {
            intVars["popped"] = intArrays[arrName].back();
            doubleVars["popped"] = intVars["popped"];
            intArrays[arrName].pop_back();
        }
    }
}

void builtin_array_pop_str(vector<string> args) {
    if (args.size() >= 1) {
        string arrName = args[0];
        if (strArrays.count(arrName) && !strArrays[arrName].empty()) {
            strVars["popped"] = strArrays[arrName].back();
            strArrays[arrName].pop_back();
        }
    }
}

void builtin_array_pop_float(vector<string> args) {
    if (args.size() >= 1) {
        string arrName = args[0];
        if (doubleArrays.count(arrName) && !doubleArrays[arrName].empty()) {
            doubleVars["popped"] = doubleArrays[arrName].back();
            intVars["popped"] = (int)doubleVars["popped"];
            doubleArrays[arrName].pop_back();
        }
    }
}

void builtin_array_size(vector<string> args) {
    if (args.size() >= 1) {
        string arrName = args[0];
        int size = 0;
        if (intArrays.count(arrName)) {
            size = (int)intArrays[arrName].size();
        } else if (strArrays.count(arrName)) {
            size = (int)strArrays[arrName].size();
        } else if (doubleArrays.count(arrName)) {
            size = (int)doubleArrays[arrName].size();
        }
        intVars["size"] = size;
        doubleVars["size"] = size;
    }
}

void builtin_array_sort(vector<string> args) {
    if (args.size() >= 1) {
        string arrName = args[0];
        if (intArrays.count(arrName)) {
            sort(intArrays[arrName].begin(), intArrays[arrName].end());
        } else if (strArrays.count(arrName)) {
            sort(strArrays[arrName].begin(), strArrays[arrName].end());
        } else if (doubleArrays.count(arrName)) {
            sort(doubleArrays[arrName].begin(), doubleArrays[arrName].end());
        }
    }
}

void builtin_array_reverse(vector<string> args) {
    if (args.size() >= 1) {
        string arrName = args[0];
        if (intArrays.count(arrName)) {
            reverse(intArrays[arrName].begin(), intArrays[arrName].end());
        } else if (strArrays.count(arrName)) {
            reverse(strArrays[arrName].begin(), strArrays[arrName].end());
        } else if (doubleArrays.count(arrName)) {
            reverse(doubleArrays[arrName].begin(), doubleArrays[arrName].end());
        }
    }
}

void builtin_array_contains(vector<string> args) {
    if (args.size() >= 2) {
        string arrName = args[0];
        string value = args[1];
        bool found = false;
        if (intArrays.count(arrName)) {
            int target = parseInt(getValueAsString(value));
            for (int i = 0; i < (int)intArrays[arrName].size(); i++) {
                if (intArrays[arrName][i] == target) {
                    found = true;
                    break;
                }
            }
        } else if (strArrays.count(arrName)) {
            string target = getValueAsString(value);
            for (int i = 0; i < (int)strArrays[arrName].size(); i++) {
                if (strArrays[arrName][i] == target) {
                    found = true;
                    break;
                }
            }
        } else if (doubleArrays.count(arrName)) {
            double target = parseDouble(getValueAsString(value));
            for (int i = 0; i < (int)doubleArrays[arrName].size(); i++) {
                if (abs(doubleArrays[arrName][i] - target) < 0.0001) {
                    found = true;
                    break;
                }
            }
        }
        intVars["contains"] = found ? 1 : 0;
        boolVars["contains"] = found;
    }
}

void builtin_array_clear(vector<string> args) {
    if (args.size() >= 1) {
        string arrName = args[0];
        if (intArrays.count(arrName)) intArrays[arrName].clear();
        else if (strArrays.count(arrName)) strArrays[arrName].clear();
        else if (doubleArrays.count(arrName)) doubleArrays[arrName].clear();
    }
}

void builtin_array_at(vector<string> args) {
    if (args.size() >= 2) {
        string arrName = args[0];
        int index = parseInt(getValueAsString(args[1]));
        if (intArrays.count(arrName) && index >= 0 && index < (int)intArrays[arrName].size()) {
            intVars["at"] = intArrays[arrName][index];
            doubleVars["at"] = intVars["at"];
        } else if (strArrays.count(arrName) && index >= 0 && index < (int)strArrays[arrName].size()) {
            strVars["at"] = strArrays[arrName][index];
        } else if (doubleArrays.count(arrName) && index >= 0 && index < (int)doubleArrays[arrName].size()) {
            doubleVars["at"] = doubleArrays[arrName][index];
            intVars["at"] = (int)doubleVars["at"];
        }
    }
}

// ============================================================================================
//                                    BUILT-IN FUNCTIONS - DICTIONARIES
// ============================================================================================
// A dictionary is stored as an ordered list of (key, value) string pairs in `dictionaries`.
// Numbers/booleans are stored as their string form and converted back on read when needed,
// keeping dictionaries beginner-friendly (one collection type, no separate int/str dict maps).
void builtin_dict_set(vector<string> args) {
    if (args.size() >= 3) {
        string dictName = args[0];
        string key = getValueAsString(args[1]);
        string value = getValueAsString(args[2]);
        vector<pair<string,string>>& d = dictionaries[dictName];
        for (int i = 0; i < (int)d.size(); i++) {
            if (d[i].first == key) {
                d[i].second = value;
                return;
            }
        }
        d.push_back(make_pair(key, value));
    }
}

void builtin_dict_get(vector<string> args) {
    strVars["dict_get"] = "";
    intVars.erase("dict_get");
    doubleVars.erase("dict_get");
    if (args.size() >= 2) {
        string dictName = args[0];
        string key = getValueAsString(args[1]);
        if (dictionaries.count(dictName)) {
            for (int i = 0; i < (int)dictionaries[dictName].size(); i++) {
                if (dictionaries[dictName][i].first == key) {
                    string value = dictionaries[dictName][i].second;
                    strVars["dict_get"] = value;
                    if (isNumber(value)) {
                        doubleVars["dict_get"] = parseDouble(value);
                        intVars["dict_get"] = (int)parseDouble(value);
                    }
                    return;
                }
            }
        }
        printWarning("Key not found in dictionary: " + key);
    }
}

void builtin_dict_remove(vector<string> args) {
    if (args.size() >= 2) {
        string dictName = args[0];
        string key = getValueAsString(args[1]);
        if (dictionaries.count(dictName)) {
            vector<pair<string,string>>& d = dictionaries[dictName];
            for (int i = 0; i < (int)d.size(); i++) {
                if (d[i].first == key) {
                    d.erase(d.begin() + i);
                    return;
                }
            }
        }
    }
}

void builtin_dict_contains(vector<string> args) {
    boolVars["dict_contains"] = false;
    if (args.size() >= 2) {
        string dictName = args[0];
        string key = getValueAsString(args[1]);
        if (dictionaries.count(dictName)) {
            for (int i = 0; i < (int)dictionaries[dictName].size(); i++) {
                if (dictionaries[dictName][i].first == key) {
                    boolVars["dict_contains"] = true;
                    break;
                }
            }
        }
    }
}

void builtin_dict_keys(vector<string> args) {
    strArrays["dict_keys"].clear();
    if (args.size() >= 1) {
        string dictName = args[0];
        if (dictionaries.count(dictName)) {
            for (int i = 0; i < (int)dictionaries[dictName].size(); i++) {
                strArrays["dict_keys"].push_back(dictionaries[dictName][i].first);
            }
        }
    }
}

void builtin_dict_size(vector<string> args) {
    intVars["dict_size"] = 0;
    if (args.size() >= 1) {
        string dictName = args[0];
        if (dictionaries.count(dictName)) {
            intVars["dict_size"] = (int)dictionaries[dictName].size();
        }
    }
}

void builtin_dict_clear(vector<string> args) {
    if (args.size() >= 1) {
        dictionaries[args[0]].clear();
    }
}

// ============================================================================================
//                                    BUILT-IN FUNCTIONS - FILES
// ============================================================================================
void builtin_file_read(vector<string> args) {
    if (args.size() >= 1) {
        string filename = getValueAsString(args[0]);
        string content = readFile(filename);
        strVars["file_content"] = content;
        intVars["file_size"] = (int)content.length();
        intVars["file_exists"] = !content.empty() ? 1 : 0;
        boolVars["file_exists"] = !content.empty();
        doubleVars["file_size"] = content.length();
    }
}

void builtin_file_write(vector<string> args) {
    if (args.size() >= 2) {
        string filename = getValueAsString(args[0]);
        string content = getValueAsString(args[1]);
        bool result = writeFile(filename, content);
        intVars["file_written"] = result ? 1 : 0;
        boolVars["file_written"] = result;
    }
}

void builtin_file_append(vector<string> args) {
    if (args.size() >= 2) {
        string filename = getValueAsString(args[0]);
        string content = getValueAsString(args[1]);
        bool result = appendFile(filename, content);
        intVars["file_appended"] = result ? 1 : 0;
        boolVars["file_appended"] = result;
    }
}

void builtin_file_exists(vector<string> args) {
    if (args.size() >= 1) {
        string filename = getValueAsString(args[0]);
        boolVars["file_exists"] = fileExists(filename);
        intVars["file_exists"] = fileExists(filename) ? 1 : 0;
    }
}

void builtin_file_size(vector<string> args) {
    if (args.size() >= 1) {
        string filename = getValueAsString(args[0]);
        intVars["file_size"] = (int)fileSize(filename);
        doubleVars["file_size"] = fileSize(filename);
    }
}

void builtin_file_delete(vector<string> args) {
    if (args.size() >= 1) {
        string filename = getValueAsString(args[0]);
        boolVars["file_deleted"] = deleteFile(filename);
        intVars["file_deleted"] = deleteFile(filename) ? 1 : 0;
    }
}

void builtin_file_copy(vector<string> args) {
    if (args.size() >= 2) {
        string src = getValueAsString(args[0]);
        string dst = getValueAsString(args[1]);
        boolVars["file_copied"] = copyFile(src, dst);
        intVars["file_copied"] = copyFile(src, dst) ? 1 : 0;
    }
}

void builtin_file_move(vector<string> args) {
    if (args.size() >= 2) {
        string src = getValueAsString(args[0]);
        string dst = getValueAsString(args[1]);
        boolVars["file_moved"] = moveFile(src, dst);
        intVars["file_moved"] = moveFile(src, dst) ? 1 : 0;
    }
}

void builtin_file_list(vector<string> args) {
    if (args.size() >= 1) {
        string path = getValueAsString(args[0]);
        vector<string> files = listFiles(path);
        strArrays["files"] = files;
        intVars["file_count"] = (int)files.size();
    }
}

// ============================================================================================
//                                    BUILT-IN FUNCTIONS - SYSTEM
// ============================================================================================
void builtin_system(vector<string> args) {
    if (args.size() >= 1) {
        string cmd = getValueAsString(args[0]);
        int result = system(cmd.c_str());
        intVars["system_result"] = result;
        doubleVars["system_result"] = result;
    }
}

void builtin_debug(vector<string> args) {
    if (args.size() >= 1) {
        string mode = getValueAsString(args[0]);
        debugMode = (mode == "on" || mode == "true" || mode == "1");
        printDebug("Debug mode: " + string(debugMode ? "ON" : "OFF"));
    }
}

void builtin_trace(vector<string> args) {
    if (args.size() >= 1) {
        string mode = getValueAsString(args[0]);
        traceMode = (mode == "on" || mode == "true" || mode == "1");
    }
}

void builtin_quiet(vector<string> args) {
    if (args.size() >= 1) {
        string mode = getValueAsString(args[0]);
        quietMode = (mode == "on" || mode == "true" || mode == "1");
    }
}

void builtin_warnings(vector<string> args) {
    if (args.size() >= 1) {
        string mode = getValueAsString(args[0]);
        warningsMode = (mode == "on" || mode == "true" || mode == "1");
    }
}

void builtin_color_output(vector<string> args) {
    if (args.size() >= 1) {
        string mode = getValueAsString(args[0]);
        colorOutput = (mode == "on" || mode == "true" || mode == "1");
    }
}

void builtin_time(vector<string> args) {
    strVars["time"] = getCurrentDateTime();
}

void builtin_clock(vector<string> args) {
    auto now = chrono::steady_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(now - programStartTime);
    doubleVars["clock"] = (double)duration.count();
    intVars["clock"] = (int)duration.count();
}

// ============================================================================================
//                                    EVALUATE EXPRESSION (FIXED)
// ============================================================================================
double evaluateExpression(string expr) {
    expr = trim(expr);
    if (expr.empty()) return 0;
    
    // Check for parentheses
    if (expr[0] == '(' && expr[expr.length()-1] == ')') {
        return evaluateExpression(expr.substr(1, expr.length()-2));
    }
    
    // Check for string concatenation
    size_t plusPos = expr.find('+');
    if (plusPos != string::npos) {
        string left = trim(expr.substr(0, plusPos));
        string right = trim(expr.substr(plusPos + 1));
        bool leftIsStr = (left[0] == '"' && left[left.length()-1] == '"') || strVars.count(left);
        bool rightIsStr = (right[0] == '"' && right[right.length()-1] == '"') || strVars.count(right);
        if (leftIsStr || rightIsStr) {
            string lstr = getValueAsString(left);
            string rstr = getValueAsString(right);
            strVars["concat"] = lstr + rstr;
            return 0;
        }
    }
    
    if (isNumber(expr)) {
        return parseDouble(expr);
    }
    
    // Check for variable
    if (intVars.count(expr)) {
        return intVars[expr];
    }
    if (doubleVars.count(expr)) {
        return doubleVars[expr];
    }
    if (boolVars.count(expr)) {
        return boolVars[expr] ? 1 : 0;
    }
    if (strVars.count(expr)) {
        return 0; // String value, not numeric
    }
    
    // Evaluate array access
    size_t arrPos = expr.find('[');
    if (arrPos != string::npos) {
        size_t endPos = expr.find(']', arrPos);
        if (endPos != string::npos) {
            string arrName = expr.substr(0, arrPos);
            string indexStr = expr.substr(arrPos + 1, endPos - arrPos - 1);
            int index = (int)evaluateExpression(indexStr);
            if (intArrays.count(arrName) && index >= 0 && index < (int)intArrays[arrName].size()) {
                return intArrays[arrName][index];
            } else if (doubleArrays.count(arrName) && index >= 0 && index < (int)doubleArrays[arrName].size()) {
                return doubleArrays[arrName][index];
            } else if (strArrays.count(arrName) && index >= 0 && index < (int)strArrays[arrName].size()) {
                strVars["at"] = strArrays[arrName][index];
                return 0;
            }
        }
    }
    
    // Replace variables in expression
    string processed = expr;
    // Replace string variables (they won't affect numeric result)
    for (map<string, string>::iterator it = strVars.begin(); it != strVars.end(); ++it) {
        string key = it->first;
        size_t pos = processed.find(key);
        while (pos != string::npos) {
            if ((pos == 0 || !isalnum(processed[pos-1])) && 
                (pos + key.length() == processed.length() || !isalnum(processed[pos+key.length()]))) {
                processed.replace(pos, key.length(), it->second);
            }
            pos = processed.find(key, pos + 1);
        }
    }
    // Replace integer variables
    for (map<string, int>::iterator it = intVars.begin(); it != intVars.end(); ++it) {
        string key = it->first;
        int val = it->second;
        size_t pos = processed.find(key);
        while (pos != string::npos) {
            if ((pos == 0 || !isalnum(processed[pos-1])) && 
                (pos + key.length() == processed.length() || !isalnum(processed[pos+key.length()]))) {
                processed.replace(pos, key.length(), to_string(val));
            }
            pos = processed.find(key, pos + 1);
        }
    }
    // Replace double variables
    for (map<string, double>::iterator it = doubleVars.begin(); it != doubleVars.end(); ++it) {
        string key = it->first;
        double val = it->second;
        size_t pos = processed.find(key);
        while (pos != string::npos) {
            if ((pos == 0 || !isalnum(processed[pos-1])) && 
                (pos + key.length() == processed.length() || !isalnum(processed[pos+key.length()]))) {
                processed.replace(pos, key.length(), to_string(val));
            }
            pos = processed.find(key, pos + 1);
        }
    }
    // Replace boolean variables
    for (map<string, bool>::iterator it = boolVars.begin(); it != boolVars.end(); ++it) {
        string key = it->first;
        string val = it->second ? "1" : "0";
        size_t pos = processed.find(key);
        while (pos != string::npos) {
            if ((pos == 0 || !isalnum(processed[pos-1])) && 
                (pos + key.length() == processed.length() || !isalnum(processed[pos+key.length()]))) {
                processed.replace(pos, key.length(), val);
            }
            pos = processed.find(key, pos + 1);
        }
    }
    
    // Parse and evaluate
    vector<double> nums;
    vector<char> ops;
    stringstream ss(processed);
    string token;
    while (ss >> token) {
        if (token == "+" || token == "-" || token == "*" || token == "/" || token == "%" || token == "^") {
            ops.push_back(token[0]);
        } else if (isNumber(token)) {
            nums.push_back(parseDouble(token));
        } else if (intVars.count(token)) {
            nums.push_back(intVars[token]);
        } else if (doubleVars.count(token)) {
            nums.push_back(doubleVars[token]);
        } else if (boolVars.count(token)) {
            nums.push_back(boolVars[token] ? 1 : 0);
        } else {
            nums.push_back(0);
        }
    }
    
    if (nums.empty()) return 0;
    if (ops.empty()) return nums[0];
    
    // Handle exponentiation first (^ has higher precedence than * / %)
    for (int i = 0; i < (int)ops.size(); i++) {
        if (ops[i] == '^') {
            double a = nums[i], b = nums[i+1];
            double c = pow(a, b);
            nums[i] = c;
            nums.erase(nums.begin() + i + 1);
            ops.erase(ops.begin() + i);
            i--;
        }
    }
    
    // Handle multiplication, division, and modulo
    for (int i = 0; i < (int)ops.size(); i++) {
        if (ops[i] == '*' || ops[i] == '/' || ops[i] == '%') {
            double a = nums[i], b = nums[i+1];
            double c;
            if (ops[i] == '*') c = a * b;
            else if (ops[i] == '/') c = (b != 0 ? a / b : 0);
            else c = (b != 0 ? fmod(a, b) : 0);
            nums[i] = c;
            nums.erase(nums.begin() + i + 1);
            ops.erase(ops.begin() + i);
            i--;
        }
    }
    
    // Handle addition and subtraction
    double result = nums[0];
    for (int i = 0; i < (int)ops.size(); i++) {
        if (ops[i] == '+') result += nums[i+1];
        else if (ops[i] == '-') result -= nums[i+1];
    }
    return result;
}

// ============================================================================================
//                                    EVALUATE CONDITION (FIXED)
// ============================================================================================
bool evaluateCondition(const string& expr) {
    string e = trim(expr);
    if (e.empty()) return false;
    
    // Check for parentheses
    if (e[0] == '(' && e[e.length()-1] == ')') {
        return evaluateCondition(e.substr(1, e.length()-2));
    }
    
    // Check for NOT
    if (startsWith(e, "not ")) {
        return !evaluateCondition(e.substr(4));
    }
    if (startsWith(e, "!")) {
        return !evaluateCondition(e.substr(1));
    }
    
    // Check for AND (symbol: &&)
    size_t andPos = e.find("&&");
    if (andPos != string::npos) {
        string left = trim(e.substr(0, andPos));
        string right = trim(e.substr(andPos + 2));
        return evaluateCondition(left) && evaluateCondition(right);
    }
    
    // Check for AND (keyword: and) — search from right to find last " and "
    {
        size_t pos = e.rfind(" and ");
        if (pos != string::npos) {
            string left = trim(e.substr(0, pos));
            string right = trim(e.substr(pos + 5));
            return evaluateCondition(left) && evaluateCondition(right);
        }
    }
    
    // Check for OR (symbol: ||)
    size_t orPos = e.find("||");
    if (orPos != string::npos) {
        string left = trim(e.substr(0, orPos));
        string right = trim(e.substr(orPos + 2));
        return evaluateCondition(left) || evaluateCondition(right);
    }
    
    // Check for OR (keyword: or) — search from right to find last " or "
    {
        size_t pos = e.rfind(" or ");
        if (pos != string::npos) {
            string left = trim(e.substr(0, pos));
            string right = trim(e.substr(pos + 4));
            return evaluateCondition(left) || evaluateCondition(right);
        }
    }
    
    // Check for <=
    size_t lePos = e.find("<=");
    if (lePos != string::npos) {
        string left = trim(e.substr(0, lePos));
        string right = trim(e.substr(lePos + 2));
        double lval = 0, rval = 0;
        bool lIsNum = false, rIsNum = false;
        
        string lstr = getValueAsString(left);
        string rstr = getValueAsString(right);
        
        if (isNumber(lstr)) { lval = parseDouble(lstr); lIsNum = true; }
        else if (intVars.count(left)) { lval = intVars[left]; lIsNum = true; }
        else if (doubleVars.count(left)) { lval = doubleVars[left]; lIsNum = true; }
        else if (looksLikeArithmeticExpr(left)) { lval = evalExprForPrint(left); lIsNum = true; }
        
        if (isNumber(rstr)) { rval = parseDouble(rstr); rIsNum = true; }
        else if (intVars.count(right)) { rval = intVars[right]; rIsNum = true; }
        else if (doubleVars.count(right)) { rval = doubleVars[right]; rIsNum = true; }
        else if (looksLikeArithmeticExpr(right)) { rval = evalExprForPrint(right); rIsNum = true; }
        
        if (lIsNum && rIsNum) return lval <= rval;
        return false;
    }
    
    // Check for >=
    size_t gePos = e.find(">=");
    if (gePos != string::npos) {
        string left = trim(e.substr(0, gePos));
        string right = trim(e.substr(gePos + 2));
        double lval = 0, rval = 0;
        bool lIsNum = false, rIsNum = false;
        
        string lstr = getValueAsString(left);
        string rstr = getValueAsString(right);
        
        if (isNumber(lstr)) { lval = parseDouble(lstr); lIsNum = true; }
        else if (intVars.count(left)) { lval = intVars[left]; lIsNum = true; }
        else if (doubleVars.count(left)) { lval = doubleVars[left]; lIsNum = true; }
        else if (looksLikeArithmeticExpr(left)) { lval = evalExprForPrint(left); lIsNum = true; }
        
        if (isNumber(rstr)) { rval = parseDouble(rstr); rIsNum = true; }
        else if (intVars.count(right)) { rval = intVars[right]; rIsNum = true; }
        else if (doubleVars.count(right)) { rval = doubleVars[right]; rIsNum = true; }
        else if (looksLikeArithmeticExpr(right)) { rval = evalExprForPrint(right); rIsNum = true; }
        
        if (lIsNum && rIsNum) return lval >= rval;
        return false;
    }
    
    // Check for <
    size_t ltPos = e.find('<');
    if (ltPos != string::npos && e.find("<=") == string::npos) {
        string left = trim(e.substr(0, ltPos));
        string right = trim(e.substr(ltPos + 1));
        double lval = 0, rval = 0;
        bool lIsNum = false, rIsNum = false;
        
        string lstr = getValueAsString(left);
        string rstr = getValueAsString(right);
        
        if (isNumber(lstr)) { lval = parseDouble(lstr); lIsNum = true; }
        else if (intVars.count(left)) { lval = intVars[left]; lIsNum = true; }
        else if (doubleVars.count(left)) { lval = doubleVars[left]; lIsNum = true; }
        else if (looksLikeArithmeticExpr(left)) { lval = evalExprForPrint(left); lIsNum = true; }
        
        if (isNumber(rstr)) { rval = parseDouble(rstr); rIsNum = true; }
        else if (intVars.count(right)) { rval = intVars[right]; rIsNum = true; }
        else if (doubleVars.count(right)) { rval = doubleVars[right]; rIsNum = true; }
        else if (looksLikeArithmeticExpr(right)) { rval = evalExprForPrint(right); rIsNum = true; }
        
        if (lIsNum && rIsNum) return lval < rval;
        return false;
    }
    
    // Check for >
    size_t gtPos = e.find('>');
    if (gtPos != string::npos && e.find(">=") == string::npos) {
        string left = trim(e.substr(0, gtPos));
        string right = trim(e.substr(gtPos + 1));
        double lval = 0, rval = 0;
        bool lIsNum = false, rIsNum = false;
        
        string lstr = getValueAsString(left);
        string rstr = getValueAsString(right);
        
        if (isNumber(lstr)) { lval = parseDouble(lstr); lIsNum = true; }
        else if (intVars.count(left)) { lval = intVars[left]; lIsNum = true; }
        else if (doubleVars.count(left)) { lval = doubleVars[left]; lIsNum = true; }
        else if (looksLikeArithmeticExpr(left)) { lval = evalExprForPrint(left); lIsNum = true; }
        
        if (isNumber(rstr)) { rval = parseDouble(rstr); rIsNum = true; }
        else if (intVars.count(right)) { rval = intVars[right]; rIsNum = true; }
        else if (doubleVars.count(right)) { rval = doubleVars[right]; rIsNum = true; }
        else if (looksLikeArithmeticExpr(right)) { rval = evalExprForPrint(right); rIsNum = true; }
        
        if (lIsNum && rIsNum) return lval > rval;
        return false;
    }
    
    // Check for == (FIXED)
    size_t eqPos = e.find("==");
    if (eqPos != string::npos) {
        string left = trim(e.substr(0, eqPos));
        string right = trim(e.substr(eqPos + 2));
        
        string lstr = getValueAsString(left);
        string rstr = getValueAsString(right);
        
        // Try numeric comparison
        if (isNumber(lstr) && isNumber(rstr)) {
            return abs(parseDouble(lstr) - parseDouble(rstr)) < 0.0001;
        }
        
        // Try evaluating either side as an arithmetic expression (e.g. "x+5 == 10")
        if (looksLikeArithmeticExpr(left) || looksLikeArithmeticExpr(right)) {
            double lval = looksLikeArithmeticExpr(left) ? evalExprForPrint(left) : parseDouble(lstr);
            double rval = looksLikeArithmeticExpr(right) ? evalExprForPrint(right) : parseDouble(rstr);
            return abs(lval - rval) < 0.0001;
        }
        
        // Try boolean comparison
        if (isBoolean(lstr) && isBoolean(rstr)) {
            bool lb = (lstr == "true" || lstr == "TRUE" || lstr == "yes");
            bool rb = (rstr == "true" || rstr == "TRUE" || rstr == "yes");
            return lb == rb;
        }
        
        // String comparison
        return lstr == rstr;
    }
    
    // Check for !=
    size_t nePos = e.find("!=");
    if (nePos != string::npos) {
        string left = trim(e.substr(0, nePos));
        string right = trim(e.substr(nePos + 2));
        
        string lstr = getValueAsString(left);
        string rstr = getValueAsString(right);
        
        // Try numeric comparison
        if (isNumber(lstr) && isNumber(rstr)) {
            return abs(parseDouble(lstr) - parseDouble(rstr)) >= 0.0001;
        }
        
        // Try evaluating either side as an arithmetic expression (e.g. "x+5 != 10")
        if (looksLikeArithmeticExpr(left) || looksLikeArithmeticExpr(right)) {
            double lval = looksLikeArithmeticExpr(left) ? evalExprForPrint(left) : parseDouble(lstr);
            double rval = looksLikeArithmeticExpr(right) ? evalExprForPrint(right) : parseDouble(rstr);
            return abs(lval - rval) >= 0.0001;
        }
        
        // Try boolean comparison
        if (isBoolean(lstr) && isBoolean(rstr)) {
            bool lb = (lstr == "true" || lstr == "TRUE" || lstr == "yes");
            bool rb = (rstr == "true" || rstr == "TRUE" || rstr == "yes");
            return lb != rb;
        }
        
        // String comparison
        return lstr != rstr;
    }
    
    // Check for simple variable
    if (e == "true" || e == "TRUE" || e == "yes") return true;
    if (e == "false" || e == "FALSE" || e == "no") return false;
    
    if (boolVars.count(e)) {
        return boolVars[e];
    }
    
    if (intVars.count(e)) {
        return intVars[e] != 0;
    }
    
    if (doubleVars.count(e)) {
        return doubleVars[e] != 0;
    }
    
    if (isNumber(e)) {
        return parseDouble(e) != 0;
    }
    
    // Check if it's a non-empty string
    if (strVars.count(e)) {
        return !strVars[e].empty();
    }
    
    return false;
}

// ============================================================================================
//                                    SET VARIABLE (FIXED)
// ============================================================================================
// True if `tok` (already trimmed) is a "call funcName(args)" expression rather than
// a plain value. Used so "x = call add(5,7)" and "println call add(5,7)" can treat
// a function call as an expression, on top of "call add(5,7)" working as a statement.
bool isCallExpr(const string& tok) {
    if (tok.length() < 5) return false;
    string head = toLower(tok.substr(0, 4));
    if (head != "call") return false;
    if (tok.length() > 4 && tok[4] != ' ') return false;
    return true;
}

// Splits "a, foo(b,c), d" into ["a", "foo(b,c)", "d"] -- a comma at top level
// (i.e. not inside nested parentheses/brackets or quotes) ends an argument, but
// commas belonging to a nested call's own argument list do not. This is what
// makes call-expressions usable as arguments to other calls (Bug 2), since the
// old splitString(argsStr, ",") split blindly on every comma and shredded any
// nested "call add(2,3)" into "call add(2" and "3)".
vector<string> splitArgsTopLevel(const string& s) {
    vector<string> result;
    int depth = 0;
    bool inStr = false;
    char strCh = 0;
    string cur;
    for (size_t i = 0; i < s.length(); i++) {
        char c = s[i];
        if (inStr) {
            cur += c;
            if (c == strCh) inStr = false;
            continue;
        }
        if (c == '"' || c == '\'') { inStr = true; strCh = c; cur += c; continue; }
        if (c == '(' || c == '[') { depth++; cur += c; continue; }
        if (c == ')' || c == ']') { depth--; cur += c; continue; }
        if (c == ',' && depth == 0) {
            result.push_back(cur);
            cur.clear();
            continue;
        }
        cur += c;
    }
    if (!trim(cur).empty() || !result.empty()) result.push_back(cur);
    return result;
}

string evalCallExpr(const string& callTok); // forward decl (defined below; mutually used with evalArgToken)

// Scans `expr` for any "call funcName(...)" occurring anywhere inside it (not
// just when the whole string is a call), evaluates each one (recursively --
// evalCallExpr resolves any calls nested in ITS OWN arguments too), and
// substitutes the formatted result back into the string in place. This is what
// lets a function call be used inside a larger expression anywhere, e.g.
// "return n * call factorial(n-1)" or "call add(x + call bar(), 2)".
string substituteCallExprs(const string& expr) {
    string result = expr;
    size_t pos = 0;
    while (true) {
        size_t callPos = string::npos;
        for (size_t i = pos; i + 4 <= result.length(); i++) {
            bool wordStart = (i == 0 || (!isalnum((unsigned char)result[i-1]) && result[i-1] != '_'));
            bool wordEnd = (i + 4 == result.length()) ||
                           (!isalnum((unsigned char)result[i+4]) && result[i+4] != '_');
            if (wordStart && wordEnd && toLower(result.substr(i, 4)) == "call") {
                callPos = i;
                break;
            }
        }
        if (callPos == string::npos) break;

        size_t j = callPos + 4;
        while (j < result.length() && result[j] == ' ') j++;
        size_t nameStart = j;
        while (j < result.length() && (isalnum((unsigned char)result[j]) || result[j] == '_')) j++;
        if (j == nameStart) { pos = callPos + 4; continue; } // "call" not followed by a name; skip
        while (j < result.length() && result[j] == ' ') j++;
        if (j >= result.length() || result[j] != '(') { pos = callPos + 4; continue; } // no parens; leave alone

        int depth = 0;
        size_t k = j;
        for (; k < result.length(); k++) {
            if (result[k] == '(') depth++;
            else if (result[k] == ')') { depth--; if (depth == 0) { k++; break; } }
        }
        size_t callEnd = k; // one past the matching ')'
        string callTok = result.substr(callPos, callEnd - callPos);
        string value = evalCallExpr(callTok);
        result = result.substr(0, callPos) + value + result.substr(callEnd);
        pos = callPos + value.length();
    }
    return result;
}

// Resolves a single argument token: if it is itself a "call funcName(...)"
// expression, evaluate it recursively (this is what makes nested/chained calls
// like "call add(call add(2,3),10)" work -- Bug 1 & Bug 2). Otherwise the token
// is left untouched, exactly like before.
string evalArgToken(const string& tok) {
    string t = trim(tok);
    if (toLower(t).find("call") == string::npos) return t;
    return substituteCallExprs(t);
}

// Parses "call funcName(a, b, c)" (or "call funcName a b c"), invokes the function,
// and returns its value already formatted as Mini source text (e.g. 12, 3.5, true,
// "hi" with quotes, or [1, 2, 3] for arrays) -- the same format return statements
// produce. Returns "" (and prints an error) if the function doesn't exist.
// Arguments are resolved recursively via evalArgToken so nested calls anywhere in
// the argument list are evaluated before the outer call runs.
string evalCallExpr(const string& callTok) {
    string rest = trim(callTok.substr(4));
    // Find the function name (up to the first '(' or whitespace) manually --
    // NOT via stringstream's >> operator, which stops at the first whitespace
    // and would mis-parse something like "add(call add(2,3), 10)" (the space
    // after the inner comma would truncate funcName to "add(call"). Nested
    // calls can legally contain spaces anywhere in their argument list, so the
    // outer call's own '(' must be located directly.
    size_t openParen = rest.find('(');
    vector<string> args;
    string funcName;
    if (openParen != string::npos) {
        funcName = trim(rest.substr(0, openParen));
        int depth = 1;
        size_t i = openParen + 1;
        size_t argsStart = i;
        for (; i < rest.length() && depth > 0; i++) {
            if (rest[i] == '(') depth++;
            else if (rest[i] == ')') depth--;
        }
        size_t closeParen = i - 1; // index of the matching ')'
        string argsStr = rest.substr(argsStart, closeParen - argsStart);
        if (!trim(argsStr).empty()) {
            args = splitArgsTopLevel(argsStr);
            for (int j = 0; j < (int)args.size(); j++) args[j] = evalArgToken(args[j]);
        }
    } else {
        stringstream rs(rest);
        rs >> funcName;
        string arg;
        while (rs >> arg) args.push_back(evalArgToken(arg));
    }
    if (functions.count(funcName)) {
        return functions[funcName](args);
    }
    printError("Function not found: " + funcName);
    return "";
}

void setVariable(const string& var, const string& value) {
    string val = trim(value);
    
    // Check if it's a system variable
    if (systemVariables.count(var)) {
        printWarning("Cannot modify system variable: " + var);
        return;
    }
    
    // Check for "call funcName(args)" on the right-hand side, e.g. "x = call add(5,7)".
    // Evaluate the call first, then re-enter setVariable with the plain result value
    // so it gets typed (int/float/bool/string) exactly like any other literal.
    if (!val.empty() && isCallExpr(val)) {
        string result = evalCallExpr(val);
        setVariable(var, result);
        return;
    }
    
    // Check for an input function call on the right-hand side, e.g.
    // "choice = input \"Enter 1 or 2: \"" or "n = input_int \"Age: \"".
    // Without this, expressions like this fall through to the "default to string"
    // case below and the literal text "input ..." gets stored instead of actually
    // prompting and reading from the console.
    if (!val.empty()) {
        stringstream vs(val);
        string firstTok;
        vs >> firstTok;
        string firstLower = toLower(firstTok);
        if (firstLower == "input" || firstLower == "input_int" || firstLower == "input_str" ||
            firstLower == "input_bool" || firstLower == "input_char") {
            string prompt;
            getline(vs, prompt);
            prompt = trim(prompt);
            vector<string> args;
            if (!prompt.empty()) args.push_back(prompt);
            
            if (firstLower == "input") builtin_input(args);
            else if (firstLower == "input_int") builtin_input_int(args);
            else if (firstLower == "input_str") builtin_input_str(args);
            else if (firstLower == "input_bool") builtin_input_bool(args);
            else if (firstLower == "input_char") builtin_input_char(args);
            
            // Assign only the single semantically-correct type to the target variable
            // (matching every other assignment path in this function), instead of
            // copying all four scratch "input" variables indiscriminately -- doing that
            // would leave the variable present in strVars too, which makes
            // evaluateExpression treat it as a string and break arithmetic like "age + 1".
            intVars.erase(var);
            doubleVars.erase(var);
            strVars.erase(var);
            boolVars.erase(var);
            
            if (firstLower == "input_int") {
                intVars[var] = intVars.count("input") ? intVars["input"] : 0;
            } else if (firstLower == "input_bool") {
                boolVars[var] = boolVars.count("input") ? boolVars["input"] : false;
            } else if (firstLower == "input_str" || firstLower == "input_char") {
                strVars[var] = strVars.count("input") ? strVars["input"] : "";
            } else {
                // "input" auto-detect: mirror builtin_input's own type detection on the raw text
                string raw = strVars.count("input") ? strVars["input"] : "";
                if (isInteger(raw)) {
                    intVars[var] = parseInt(raw);
                } else if (isNumber(raw)) {
                    doubleVars[var] = parseDouble(raw);
                } else if (isBoolean(raw)) {
                    boolVars[var] = (raw == "true" || raw == "TRUE" || raw == "yes");
                } else {
                    strVars[var] = raw;
                }
            }
            return;
        }
    }
    
    // Check for array creation
    if (val[0] == '[' && val[val.length()-1] == ']') {
        string inner = val.substr(1, val.length()-2);
        vector<string> items = splitString(inner, ",");
        bool isIntArray = true;
        bool isFloatArray = false;
        bool isStrArray = false;
        
        for (int i = 0; i < (int)items.size(); i++) {
            string item = trim(items[i]);
            if (item[0] == '"' && item[item.length()-1] == '"') {
                isStrArray = true;
                isIntArray = false;
            } else if (!isNumber(item)) {
                isStrArray = true;
                isIntArray = false;
            } else if (item.find('.') != string::npos) {
                isFloatArray = true;
            }
        }
        
        if (isStrArray) {
            strArrays[var].clear();
            for (int i = 0; i < (int)items.size(); i++) {
                string item = trim(items[i]);
                if (item[0] == '"' && item[item.length()-1] == '"') {
                    item = item.substr(1, item.length()-2);
                }
                strArrays[var].push_back(item);
            }
            // Remove from other types
            intArrays.erase(var);
            doubleArrays.erase(var);
        } else if (isFloatArray) {
            doubleArrays[var].clear();
            for (int i = 0; i < (int)items.size(); i++) {
                string item = trim(items[i]);
                doubleArrays[var].push_back(parseDouble(item));
            }
            // Remove from other types
            intArrays.erase(var);
            strArrays.erase(var);
        } else {
            intArrays[var].clear();
            for (int i = 0; i < (int)items.size(); i++) {
                string item = trim(items[i]);
                intArrays[var].push_back(parseInt(item));
            }
            // Remove from other types
            strArrays.erase(var);
            doubleArrays.erase(var);
        }
        return;
    }
    
    // Check for string
    if (val[0] == '"' && val[val.length()-1] == '"') {
        strVars[var] = unescapeString(val.substr(1, val.length()-2));
        // Remove from other types
        intVars.erase(var);
        doubleVars.erase(var);
        boolVars.erase(var);
        return;
    }
    
    // Check for char
    if (val[0] == '\'' && val[val.length()-1] == '\'') {
        strVars[var] = string(1, val[1]);
        intVars.erase(var);
        doubleVars.erase(var);
        boolVars.erase(var);
        return;
    }
    
    // Check for boolean
    if (val == "true" || val == "TRUE" || val == "yes") {
        boolVars[var] = true;
        intVars.erase(var);
        doubleVars.erase(var);
        strVars.erase(var);
        return;
    }
    if (val == "false" || val == "FALSE" || val == "no") {
        boolVars[var] = false;
        intVars.erase(var);
        doubleVars.erase(var);
        strVars.erase(var);
        return;
    }
    
    // Check for number
    if (isNumber(val)) {
        if (val.find('.') != string::npos || val.find('e') != string::npos) {
            doubleVars[var] = parseDouble(val);
            // Remove from other types
            intVars.erase(var);
            strVars.erase(var);
            boolVars.erase(var);
        } else {
            intVars[var] = parseInt(val);
            // Remove from other types
            doubleVars.erase(var);
            strVars.erase(var);
            boolVars.erase(var);
        }
        return;
    }
    
    // Check for array indexing on the right-hand side (e.g., "x = nums[0]")
    size_t arrPos = val.find('[');
    if (arrPos != string::npos && val[val.length()-1] == ']') {
        string arrName = trim(val.substr(0, arrPos));
        string indexStr = val.substr(arrPos + 1, val.length() - arrPos - 2);
        int index = (int)evaluateExpression(indexStr);

        // Remove variable from other types first
        intVars.erase(var);
        doubleVars.erase(var);
        strVars.erase(var);
        boolVars.erase(var);

        if (intArrays.count(arrName) && index >= 0 && index < (int)intArrays[arrName].size()) {
            intVars[var] = intArrays[arrName][index];
            return;
        }
        if (doubleArrays.count(arrName) && index >= 0 && index < (int)doubleArrays[arrName].size()) {
            doubleVars[var] = doubleArrays[arrName][index];
            return;
        }
        if (strArrays.count(arrName) && index >= 0 && index < (int)strArrays[arrName].size()) {
            strVars[var] = strArrays[arrName][index];
            return;
        }
        // If array not found or index out of bounds, fall through to default
    }

    // Try to evaluate expression
    if (val.find('+') != string::npos || val.find('-') != string::npos ||
        val.find('*') != string::npos || val.find('/') != string::npos ||
        intVars.count(val) || doubleVars.count(val) || boolVars.count(val)) {
        
        double result = evaluateExpression(val);
        if (result == (int)result) {
            intVars[var] = (int)result;
            doubleVars.erase(var);
            strVars.erase(var);
            boolVars.erase(var);
        } else {
            doubleVars[var] = result;
            intVars.erase(var);
            strVars.erase(var);
            boolVars.erase(var);
        }
        return;
    }
    
    // Copy from another variable
    if (intVars.count(val)) {
        intVars[var] = intVars[val];
        doubleVars.erase(var);
        strVars.erase(var);
        boolVars.erase(var);
        return;
    }
    if (doubleVars.count(val)) {
        doubleVars[var] = doubleVars[val];
        intVars.erase(var);
        strVars.erase(var);
        boolVars.erase(var);
        return;
    }
    if (strVars.count(val)) {
        strVars[var] = strVars[val];
        intVars.erase(var);
        doubleVars.erase(var);
        boolVars.erase(var);
        return;
    }
    if (boolVars.count(val)) {
        boolVars[var] = boolVars[val];
        intVars.erase(var);
        doubleVars.erase(var);
        strVars.erase(var);
        return;
    }
    
    // Default to string
    strVars[var] = val;
    intVars.erase(var);
    doubleVars.erase(var);
    boolVars.erase(var);
}

// ============================================================================================
//                                    HELP FUNCTION (FIXED - ASCII ONLY)
// ============================================================================================
void builtin_help(vector<string> args) {
    
    cout << colorize("BASIC COMMANDS", COLOR_YELLOW) << endl;
    cout << "  print [text|var]       - Print without newline               " << endl;
    cout << "  println [text|var]     - Print with newline                 " << endl;
    cout << "  input [prompt]         - Get user input (auto-detects type)  " << endl;
    cout << "  input_int [prompt]     - Get integer input                  " << endl;
    cout << "  input_str [prompt]     - Get string input                   " << endl;
    cout << "  input_bool [prompt]    - Get boolean input                  " << endl;
    cout << "  input_char [prompt]    - Get character input                " << endl;
    cout << "  clear                  - Clear screen                       " << endl;
    cout << "  help                   - Show this help                     " << endl;
    cout << "  exit                   - Exit the program                   " << endl;
    cout << endl;
    
    cout << colorize("VARIABLES & TYPES", COLOR_YELLOW) << endl;
    cout << "  var = value            - Set variable (auto-type)            " << endl;
    cout << "  let var = value        - Declare variable                    " << endl;
    cout << "  const var = value      - Constant variable                  " << endl;
    cout << "  var += value           - Add to variable                     " << endl;
    cout << "  var -= value           - Subtract from variable              " << endl;
    cout << "  var *= value           - Multiply variable                   " << endl;
    cout << "  var /= value           - Divide variable                     " << endl;
    cout << "  inc var                - Increment by 1                      " << endl;
    cout << "  dec var                - Decrement by 1                      " << endl;
    cout << "  delete var             - Delete variable                     " << endl;
    cout << "  vars                   - List all variables                  " << endl;
    cout << "  type var / typeof var  - Show variable type                  " << endl;
    cout << "  clear_vars             - Clear all variables                 " << endl;
    cout << "  wait ms                - Wait/sleep for milliseconds         " << endl;
    cout << endl;
    
    cout << colorize("DATA TYPES", COLOR_YELLOW) << endl;
    cout << "  int    - Integer numbers (e.g., 42, -10, 0)                  " << endl;
    cout << "  float  - Floating point numbers (e.g., 3.14, -2.5)          " << endl;
    cout << "  string - Text strings (e.g., \"Hello\")                       " << endl;
    cout << "  bool   - Boolean values (true/false)                         " << endl;
    cout << "  array  - Lists of values (e.g., [1, 2, 3])                   " << endl;
    cout << endl;
    
    cout << colorize("CONTROL FLOW", COLOR_YELLOW) << endl;
    cout << "  if condition ... endif       - If statement                  " << endl;
    cout << "  if condition ... else ... endif - If-else statement         " << endl;
    cout << "  if condition ... elif ... endif - If-elif-else chain        " << endl;
    cout << "  while condition ... endwhile - While loop                    " << endl;
    cout << "  for var=start to end ... endfor - For loop                  " << endl;
    cout << "  forstep var=start to end step ... endfor - For with step    " << endl;
    cout << "  repeat n times ... endrepeat - Repeat n times               " << endl;
    cout << "  foreach var in arr ... endforeach - Iterate over array     " << endl;
    cout << "  break                        - Break out of loop            " << endl;
    cout << "  continue                     - Skip to next loop iteration  " << endl;
    cout << endl;
    
    cout << colorize("FUNCTIONS", COLOR_YELLOW) << endl;
    cout << "  func name(params) ... endfunc - Define function             " << endl;
    cout << "  return [value]                - Return int/float/bool/string/array" << endl;
    cout << "  call name(args)               - Call function as a statement " << endl;
    cout << "  x = call name(args)           - Call function as an expression" << endl;
    cout << "  println call name(args)       - Call inside print/println too" << endl;
    cout << "  call add(call add(2,3), 10)   - Calls can nest / be used as args" << endl;
    cout << "  return call other()           - Return the result of another call" << endl;
    cout << "  return n * call f(n-1)        - Calls can appear inside expressions" << endl;
    cout << "  return x == 5                 - Return a boolean expression         " << endl;
    cout << "  return [1, 2, 3]              - Return an array                     " << endl;
    cout << endl;
    
    cout << colorize("STRING FUNCTIONS", COLOR_YELLOW) << endl;
    cout << "  len var               - Get length of string or array       " << endl;
    cout << "  str_len var           - Get string length                    " << endl;
    cout << "  str_substr var start len - Get substring                    " << endl;
    cout << "  str_replace var from to - Replace substring                 " << endl;
    cout << "  str_contains var sub  - Check if contains substring         " << endl;
    cout << "  str_find var sub      - Find substring position             " << endl;
    cout << "  str_trim var          - Remove whitespace                   " << endl;
    cout << "  str_upper var         - Convert to uppercase                " << endl;
    cout << "  str_lower var         - Convert to lowercase                " << endl;
    cout << "  str_capitalize var    - Capitalize first letter             " << endl;
    cout << "  str_repeat var n      - Repeat string n times               " << endl;
    cout << "  str_split var delim   - Split string into array             " << endl;
    cout << "  str_join arr delim    - Join array into string              " << endl;
    cout << "  str_starts_with var prefix - Check if string starts with    " << endl;
    cout << "  str_ends_with var suffix   - Check if string ends with      " << endl;
    cout << endl;
    
    cout << colorize("ARRAY FUNCTIONS", COLOR_YELLOW) << endl;
    cout << "  arr = [1, 2, 3]        - Create array                       " << endl;
    cout << "  arr[0] = value         - Set array element                  " << endl;
    cout << "  println arr[0]         - Print an array element directly    " << endl;
    cout << "  array_push arr value   - Add element to end                 " << endl;
    cout << "  array_pop arr          - Remove last element                " << endl;
    cout << "  array_size arr         - Get array size                     " << endl;
    cout << "  array_sort arr         - Sort array                         " << endl;
    cout << "  array_reverse arr      - Reverse array                      " << endl;
    cout << "  array_contains arr value - Check if value exists           " << endl;
    cout << "  array_clear arr        - Clear array                        " << endl;
    cout << "  array_at arr index     - Get element at index               " << endl;
    cout << endl;
    
    cout << colorize("DICTIONARY FUNCTIONS", COLOR_YELLOW) << endl;
    cout << "  dict_set dict key value - Set a key to a value              " << endl;
    cout << "  dict_get dict key      - Get value for a key (-> dict_get)  " << endl;
    cout << "  dict_remove dict key   - Remove a key                       " << endl;
    cout << "  dict_contains dict key - Check if key exists (-> dict_contains)" << endl;
    cout << "  dict_keys dict         - List all keys (-> dict_keys array) " << endl;
    cout << "  dict_size dict         - Number of keys (-> dict_size)      " << endl;
    cout << "  dict_clear dict        - Remove all keys                    " << endl;
    cout << endl;
    
    cout << colorize("MATH FUNCTIONS", COLOR_YELLOW) << endl;
    cout << "  sin(x), cos(x), tan(x)     - Trig functions (radians)       " << endl;
    cout << "  sin_deg(x), cos_deg(x), tan_deg(x) - Trig functions (deg)  " << endl;
    cout << "  sqrt(x)                   - Square root                     " << endl;
    cout << "  pow(x,y)                  - Power (x^y)                     " << endl;
    cout << "  abs(x)                    - Absolute value                  " << endl;
    cout << "  min(a,b), max(a,b)        - Min/Max of two values           " << endl;
    cout << "  clamp(x,min,max)          - Clamp value between min and max " << endl;
    cout << "  floor(x)                  - Round down to integer           " << endl;
    cout << "  ceil(x)                   - Round up to integer             " << endl;
    cout << "  round(x)                  - Round to nearest integer        " << endl;
    cout << "  gcd(a,b), lcm(a,b)        - GCD and LCM                     " << endl;
    cout << "  factorial(n)              - Factorial (n!)                  " << endl;
    cout << "  fibonacci(n)              - Fibonacci number                " << endl;
    cout << "  is_prime(n)               - Check if prime                  " << endl;
    cout << "  lerp(a,b,t)               - Linear interpolation            " << endl;
    cout << endl;
    
    cout << colorize("CONSTANTS", COLOR_YELLOW) << endl;
    cout << "  PI                    - 3.14159... (read-only)              " << endl;
    cout << "  E                     - 2.71828... (read-only)              " << endl;
    cout << "  true, false           - Boolean literals                    " << endl;
    cout << endl;
    
    cout << colorize("RANDOM FUNCTIONS", COLOR_YELLOW) << endl;
    cout << "  rand [max]            - Random number 0 to max-1            " << endl;
    cout << "  randrange [min] [max] - Random number min to max (inclusive)" << endl;
    cout << "  rand_float [min] [max] - Random float between min and max   " << endl;
    cout << "  rand_str [length]     - Random string of given length       " << endl;
    cout << "  rand_choice [list]    - Random choice from comma-separated  " << endl;
    cout << endl;
    
    cout << colorize("FILE OPERATIONS", COLOR_YELLOW) << endl;
    cout << "  file_read filename    - Read file content                    " << endl;
    cout << "  file_write filename content - Write file                     " << endl;
    cout << "  file_append filename content - Append to file               " << endl;
    cout << "  file_exists filename  - Check if file exists                " << endl;
    cout << "  file_size filename    - Get file size                       " << endl;
    cout << "  file_delete filename  - Delete file                         " << endl;
    cout << "  file_copy src dst     - Copy file                           " << endl;
    cout << "  file_move src dst     - Move file                           " << endl;
    cout << "  file_list path        - List files in directory             " << endl;
    cout << endl;
    
    cout << colorize("SYSTEM & DEBUGGING", COLOR_YELLOW) << endl;
    cout << "  system cmd            - Run system command                   " << endl;
    cout << "  time                  - Get current date/time               " << endl;
    cout << "  clock                 - Get elapsed program time (ms)       " << endl;
    cout << "  debug on|off          - Enable/disable debug mode           " << endl;
    cout << "  trace on|off          - Enable/disable trace mode           " << endl;
    cout << "  quiet on|off          - Enable/disable quiet mode           " << endl;
    cout << "  warnings on|off       - Enable/disable warnings             " << endl;
    cout << "  color_output on|off   - Enable/disable colored output       " << endl;
    cout << "  sleep ms              - Sleep for milliseconds              " << endl;
    cout << "  beep [freq] [dur]     - Play beep sound                    " << endl;
    cout << "  gotoxy x y            - Move cursor to position             " << endl;
    cout << "  color n               - Set console color                   " << endl;
    cout << "  key                   - Get key press (non-blocking)        " << endl;
    cout << "  key_wait              - Wait for key press (blocking)       " << endl;
    cout << "  pause                 - Wait for any key press              " << endl;
    cout << endl;
    
    cout << colorize("CONDITIONS", COLOR_YELLOW) << endl;
    cout << "  ==  - Equal to                    !=  - Not equal to          " << endl;
    cout << "  <   - Less than                   >   - Greater than         " << endl;
    cout << "  <=  - Less than or equal to       >=  - Greater than or eq   " << endl;
    cout << "  and - Logical AND (keyword)       ||  - Logical OR (symbol)  " << endl;
    cout << "  or  - Logical OR (keyword)        &&  - Logical AND (symbol) " << endl;
    cout << "  not - Logical NOT (keyword)       !   - Logical NOT (short)  " << endl;
    cout << endl;
    
    cout << colorize("EXAMPLES", COLOR_YELLOW) << endl;
    cout << "  println \"Hello, World!\"                                    " << endl;
    cout << "  name = input \"What's your name? \"                          " << endl;
    cout << "  println \"Hello, \" + name                                   " << endl;
    cout << "                                                                " << endl;
    cout << "  for i=1 to 10                                                 " << endl;
    cout << "    println i                                                   " << endl;
    cout << "  endfor                                                        " << endl;
    cout << "                                                                " << endl;
    cout << "  arr = [1, 2, 3, 4, 5]                                         " << endl;
    cout << "  foreach item in arr                                           " << endl;
    cout << "    println item                                                " << endl;
    cout << "  endforeach                                                    " << endl;
    cout << "                                                                " << endl;
    cout << "  if x > 0 and y > 0                                           " << endl;
    cout << "    println \"Both positive\"                                  " << endl;
    cout << "  endif                                                         " << endl;
    cout << endl;
}

// ============================================================================================
//                                    FIND MATCHING END (FIXED)
// ============================================================================================
int findMatchingEnd(int startLine, const string& startKeyword, const string& endKeyword) {
    int depth = 1;
    for (int i = startLine + 1; i < (int)programLines.size(); i++) {
        string line = trim(programLines[i]);
        if (startsWith(toLower(line), startKeyword + " ")) {
            depth++;
        } else if (line == endKeyword || line == "end") {
            depth--;
            if (depth == 0) {
                return i;
            }
        }
    }
    return -1;
}

// ============================================================================================
//                                    EXECUTE LINE (FIXED)
// ============================================================================================
void executeBlock(int start, int end);
void executeLine(const string& line) {
    string l = stripComments(line);
    if (l.empty() || l[0] == ';') return;
    
    if (traceMode) {
        cout << colorize("[TRACE] ", COLOR_MAGENTA) << l << endl;
    }
    
    stringstream ss(l);
    string cmd;
    ss >> cmd;
    string lowerCmd = toLower(cmd);
    
    // ============================================================
    // PRINT FUNCTIONS
    // ============================================================
    if (lowerCmd == "print") {
        string arg;
        getline(ss, arg);
        arg = trim(arg);
        vector<string> args;
        if (isCallExpr(arg)) args.push_back(evalCallExpr(arg));
        else args = splitPrintArgs(arg);
        builtin_print(args);
    }
    else if (lowerCmd == "println") {
        string arg;
        getline(ss, arg);
        arg = trim(arg);
        vector<string> args;
        if (isCallExpr(arg)) args.push_back(evalCallExpr(arg));
        else args = splitPrintArgs(arg);
        builtin_println(args);
    }
    else if (lowerCmd == "print_nl") {
        string arg;
        getline(ss, arg);
        arg = trim(arg);
        vector<string> args;
        if (isCallExpr(arg)) args.push_back(evalCallExpr(arg));
        else args = splitPrintArgs(arg);
        builtin_print_nl(args);
    }
    else if (lowerCmd == "print_hex") {
        string arg;
        ss >> arg;
        vector<string> args;
        args.push_back(arg);
        builtin_print_hex(args);
    }
    else if (lowerCmd == "print_bin") {
        string arg;
        ss >> arg;
        vector<string> args;
        args.push_back(arg);
        builtin_print_bin(args);
    }
    else if (lowerCmd == "print_oct") {
        string arg;
        ss >> arg;
        vector<string> args;
        args.push_back(arg);
        builtin_print_oct(args);
    }
    else if (lowerCmd == "print_float") {
        string arg;
        ss >> arg;
        vector<string> args;
        args.push_back(arg);
        builtin_print_float(args);
    }
    else if (lowerCmd == "print_table") {
        string cols, width;
        ss >> cols >> width;
        vector<string> args;
        args.push_back(cols);
        if (!width.empty()) args.push_back(width);
        builtin_print_table(args);
    }
    
    // ============================================================
    // INPUT FUNCTIONS
    // ============================================================
    else if (lowerCmd == "input") {
        string arg;
        getline(ss, arg);
        arg = trim(arg);
        vector<string> args;
        if (!arg.empty()) args.push_back(arg);
        builtin_input(args);
    }
    else if (lowerCmd == "input_int") {
        string arg;
        getline(ss, arg);
        arg = trim(arg);
        vector<string> args;
        if (!arg.empty()) args.push_back(arg);
        builtin_input_int(args);
    }
    else if (lowerCmd == "input_str") {
        string arg;
        getline(ss, arg);
        arg = trim(arg);
        vector<string> args;
        if (!arg.empty()) args.push_back(arg);
        builtin_input_str(args);
    }
    else if (lowerCmd == "input_char") {
        string arg;
        getline(ss, arg);
        arg = trim(arg);
        vector<string> args;
        if (!arg.empty()) args.push_back(arg);
        builtin_input_char(args);
    }
    else if (lowerCmd == "input_bool") {
        string arg;
        getline(ss, arg);
        arg = trim(arg);
        vector<string> args;
        if (!arg.empty()) args.push_back(arg);
        builtin_input_bool(args);
    }
    
    // ============================================================
    // SYSTEM FUNCTIONS
    // ============================================================
    else if (lowerCmd == "clear" || lowerCmd == "cls") {
        builtin_clear(vector<string>());
    }
    else if (lowerCmd == "rand") {
        string arg;
        ss >> arg;
        vector<string> args;
        if (!arg.empty()) args.push_back(arg);
        builtin_rand(args);
    }
    else if (lowerCmd == "randrange") {
        string minVal, maxVal;
        ss >> minVal >> maxVal;
        vector<string> args;
        args.push_back(minVal);
        args.push_back(maxVal);
        builtin_randrange(args);
    }
    else if (lowerCmd == "rand_float") {
        string minVal, maxVal;
        ss >> minVal >> maxVal;
        vector<string> args;
        args.push_back(minVal);
        args.push_back(maxVal);
        builtin_rand_float(args);
    }
    else if (lowerCmd == "rand_str") {
        string len;
        ss >> len;
        vector<string> args;
        args.push_back(len);
        builtin_rand_str(args);
    }
    else if (lowerCmd == "rand_choice") {
        string list;
        ss >> list;
        vector<string> args;
        args.push_back(list);
        builtin_rand_choice(args);
    }
    else if (lowerCmd == "sleep") {
        string arg;
        ss >> arg;
        vector<string> args;
        args.push_back(arg);
        builtin_sleep(args);
    }
    else if (lowerCmd == "sleep_sec" || lowerCmd == "wait") {
        string arg;
        ss >> arg;
        vector<string> args;
        args.push_back(arg);
        builtin_sleep_sec(args);
    }
    else if (lowerCmd == "gotoxy") {
        string x, y;
        ss >> x >> y;
        vector<string> args;
        args.push_back(x);
        args.push_back(y);
        builtin_gotoxy(args);
    }
    else if (lowerCmd == "color") {
        string c;
        ss >> c;
        vector<string> args;
        args.push_back(c);
        builtin_color(args);
    }
    else if (lowerCmd == "key") {
        builtin_key(vector<string>());
    }
    else if (lowerCmd == "key_wait") {
        builtin_key_wait(vector<string>());
    }
    else if (lowerCmd == "beep") {
        string freq, dur;
        ss >> freq >> dur;
        vector<string> args;
        if (!freq.empty()) args.push_back(freq);
        if (!dur.empty()) args.push_back(dur);
        builtin_beep(args);
    }
    else if (lowerCmd == "exit" || lowerCmd == "quit") {
        builtin_exit(vector<string>());
    }
    else if (lowerCmd == "help") {
        builtin_help(vector<string>());
    }
    else if (lowerCmd == "pause") {
        cout << "Press any key to continue..." << endl;
        getch_block();
    }
    
    // ============================================================
    // ARRAY FUNCTIONS
    // ============================================================
    else if (lowerCmd == "push" || lowerCmd == "pop") {
        // Beginner-friendly aliases for array_push/array_pop that auto-detect
        // the array's element type so users don't need to remember the
        // "_str"/"_float" suffixed variants.
        string rest;
        getline(ss, rest);
        vector<string> parts;
        if (rest.find(',') != string::npos) {
            parts = splitArgsTopLevel(rest);
            for (auto& p : parts) p = trim(p);
        } else {
            stringstream rs(rest);
            string tok;
            while (rs >> tok) parts.push_back(tok);
        }
        if (parts.empty()) {
            printError((lowerCmd == "push" ? string("push") : string("pop")) + " requires an array name");
        } else {
            string arrName = trim(parts[0]);
            if (lowerCmd == "push") {
                string val = parts.size() > 1 ? trim(parts[1]) : "";
                vector<string> args = { arrName, val };
                if (strArrays.count(arrName)) builtin_array_push_str(args);
                else if (doubleArrays.count(arrName)) builtin_array_push_float(args);
                else builtin_array_push(args);
            } else {
                vector<string> args = { arrName };
                if (strArrays.count(arrName)) builtin_array_pop_str(args);
                else if (doubleArrays.count(arrName)) builtin_array_pop_float(args);
                else builtin_array_pop(args);
            }
        }
    }
    else if (lowerCmd == "array_push") {
        string arrName, val;
        ss >> arrName >> val;
        vector<string> args;
        args.push_back(arrName);
        args.push_back(val);
        builtin_array_push(args);
    }
    else if (lowerCmd == "array_push_str") {
        string arrName, val;
        ss >> arrName >> val;
        vector<string> args;
        args.push_back(arrName);
        args.push_back(val);
        builtin_array_push_str(args);
    }
    else if (lowerCmd == "array_push_float") {
        string arrName, val;
        ss >> arrName >> val;
        vector<string> args;
        args.push_back(arrName);
        args.push_back(val);
        builtin_array_push_float(args);
    }
    else if (lowerCmd == "array_pop") {
        string arrName;
        ss >> arrName;
        vector<string> args;
        args.push_back(arrName);
        builtin_array_pop(args);
    }
    else if (lowerCmd == "array_pop_str") {
        string arrName;
        ss >> arrName;
        vector<string> args;
        args.push_back(arrName);
        builtin_array_pop_str(args);
    }
    else if (lowerCmd == "array_pop_float") {
        string arrName;
        ss >> arrName;
        vector<string> args;
        args.push_back(arrName);
        builtin_array_pop_float(args);
    }
    else if (lowerCmd == "array_size") {
        string arrName;
        ss >> arrName;
        vector<string> args;
        args.push_back(arrName);
        builtin_array_size(args);
    }
    else if (lowerCmd == "array_sort") {
        string arrName;
        ss >> arrName;
        vector<string> args;
        args.push_back(arrName);
        builtin_array_sort(args);
    }
    else if (lowerCmd == "array_reverse") {
        string arrName;
        ss >> arrName;
        vector<string> args;
        args.push_back(arrName);
        builtin_array_reverse(args);
    }
    else if (lowerCmd == "array_contains") {
        string arrName, val;
        ss >> arrName >> val;
        vector<string> args;
        args.push_back(arrName);
        args.push_back(val);
        builtin_array_contains(args);
    }
    else if (lowerCmd == "array_clear") {
        string arrName;
        ss >> arrName;
        vector<string> args;
        args.push_back(arrName);
        builtin_array_clear(args);
    }
    else if (lowerCmd == "array_at") {
        string arrName, idx;
        ss >> arrName >> idx;
        vector<string> args;
        args.push_back(arrName);
        args.push_back(idx);
        builtin_array_at(args);
    }
    
    // ============================================================
    // DICTIONARY FUNCTIONS
    // ============================================================
    else if (lowerCmd == "dict_set") {
        string dictName, key, value;
        ss >> dictName >> key;
        getline(ss, value);
        value = trim(value);
        vector<string> args;
        args.push_back(dictName);
        args.push_back(key);
        args.push_back(value);
        builtin_dict_set(args);
    }
    else if (lowerCmd == "dict_get") {
        string dictName, key;
        ss >> dictName >> key;
        vector<string> args;
        args.push_back(dictName);
        args.push_back(key);
        builtin_dict_get(args);
    }
    else if (lowerCmd == "dict_remove") {
        string dictName, key;
        ss >> dictName >> key;
        vector<string> args;
        args.push_back(dictName);
        args.push_back(key);
        builtin_dict_remove(args);
    }
    else if (lowerCmd == "dict_contains") {
        string dictName, key;
        ss >> dictName >> key;
        vector<string> args;
        args.push_back(dictName);
        args.push_back(key);
        builtin_dict_contains(args);
    }
    else if (lowerCmd == "dict_keys") {
        string dictName;
        ss >> dictName;
        vector<string> args;
        args.push_back(dictName);
        builtin_dict_keys(args);
    }
    else if (lowerCmd == "dict_size") {
        string dictName;
        ss >> dictName;
        vector<string> args;
        args.push_back(dictName);
        builtin_dict_size(args);
    }
    else if (lowerCmd == "dict_clear") {
        string dictName;
        ss >> dictName;
        vector<string> args;
        args.push_back(dictName);
        builtin_dict_clear(args);
    }
    
    // ============================================================
    // STRING FUNCTIONS
    // ============================================================
    else if (lowerCmd == "str_len") {
        string var;
        ss >> var;
        vector<string> args;
        args.push_back(var);
        builtin_str_len(args);
    }
    else if (lowerCmd == "str_substr") {
        string var, start, len;
        ss >> var >> start >> len;
        vector<string> args;
        args.push_back(var);
        args.push_back(start);
        args.push_back(len);
        builtin_str_substr(args);
    }
    else if (lowerCmd == "str_replace") {
        string var, from, to;
        ss >> var >> from >> to;
        vector<string> args;
        args.push_back(var);
        args.push_back(from);
        args.push_back(to);
        builtin_str_replace(args);
    }
    else if (lowerCmd == "str_contains") {
        string var, sub;
        ss >> var >> sub;
        vector<string> args;
        args.push_back(var);
        args.push_back(sub);
        builtin_str_contains(args);
    }
    else if (lowerCmd == "str_find") {
        string var, sub;
        ss >> var >> sub;
        vector<string> args;
        args.push_back(var);
        args.push_back(sub);
        builtin_str_find(args);
    }
    else if (lowerCmd == "str_starts_with") {
        string var, prefix;
        ss >> var >> prefix;
        vector<string> args;
        args.push_back(var);
        args.push_back(prefix);
        builtin_str_starts_with(args);
    }
    else if (lowerCmd == "str_ends_with") {
        string var, suffix;
        ss >> var >> suffix;
        vector<string> args;
        args.push_back(var);
        args.push_back(suffix);
        builtin_str_ends_with(args);
    }
    else if (lowerCmd == "str_trim") {
        string var;
        getline(ss, var);
        var = trim(var);
        vector<string> args;
        args.push_back(var);
        builtin_str_trim(args);
    }
    else if (lowerCmd == "str_upper") {
        string var;
        ss >> var;
        vector<string> args;
        args.push_back(var);
        builtin_str_upper(args);
    }
    else if (lowerCmd == "str_lower") {
        string var;
        ss >> var;
        vector<string> args;
        args.push_back(var);
        builtin_str_lower(args);
    }
    else if (lowerCmd == "str_capitalize") {
        string var;
        ss >> var;
        vector<string> args;
        args.push_back(var);
        builtin_str_capitalize(args);
    }
    else if (lowerCmd == "str_repeat") {
        string var, n;
        ss >> var >> n;
        vector<string> args;
        args.push_back(var);
        args.push_back(n);
        builtin_str_repeat(args);
    }
    else if (lowerCmd == "str_split") {
        string var, delim;
        ss >> var >> delim;
        vector<string> args;
        args.push_back(var);
        args.push_back(delim);
        builtin_str_split(args);
    }
    else if (lowerCmd == "str_join") {
        string arrName, delim;
        ss >> arrName >> delim;
        vector<string> args;
        args.push_back(arrName);
        args.push_back(delim);
        builtin_str_join(args);
    }
    else if (lowerCmd == "len") {
        string var;
        ss >> var;
        vector<string> args;
        args.push_back(var);
        builtin_len(args);
    }

    // ============================================================
    // MATH FUNCTIONS
    // ============================================================
    else if (lowerCmd == "sin") {
        string x;
        ss >> x;
        vector<string> args;
        args.push_back(x);
        builtin_math_sin(args);
    }
    else if (lowerCmd == "cos") {
        string x;
        ss >> x;
        vector<string> args;
        args.push_back(x);
        builtin_math_cos(args);
    }
    else if (lowerCmd == "tan") {
        string x;
        ss >> x;
        vector<string> args;
        args.push_back(x);
        builtin_math_tan(args);
    }
    else if (lowerCmd == "sin_deg") {
        string x;
        ss >> x;
        vector<string> args;
        args.push_back(x);
        builtin_math_sin_deg(args);
    }
    else if (lowerCmd == "cos_deg") {
        string x;
        ss >> x;
        vector<string> args;
        args.push_back(x);
        builtin_math_cos_deg(args);
    }
    else if (lowerCmd == "tan_deg") {
        string x;
        ss >> x;
        vector<string> args;
        args.push_back(x);
        builtin_math_tan_deg(args);
    }
    else if (lowerCmd == "sqrt") {
        string x;
        ss >> x;
        vector<string> args;
        args.push_back(x);
        builtin_math_sqrt(args);
    }
    else if (lowerCmd == "pow") {
        string x, y;
        ss >> x >> y;
        vector<string> args;
        args.push_back(x);
        args.push_back(y);
        builtin_math_pow(args);
    }
    else if (lowerCmd == "abs") {
        string x;
        ss >> x;
        vector<string> args;
        args.push_back(x);
        builtin_math_abs(args);
    }
    else if (lowerCmd == "min") {
        string a, b;
        ss >> a >> b;
        vector<string> args;
        args.push_back(a);
        args.push_back(b);
        builtin_math_min(args);
    }
    else if (lowerCmd == "max") {
        string a, b;
        ss >> a >> b;
        vector<string> args;
        args.push_back(a);
        args.push_back(b);
        builtin_math_max(args);
    }
    else if (lowerCmd == "clamp") {
        string x, minVal, maxVal;
        ss >> x >> minVal >> maxVal;
        vector<string> args;
        args.push_back(x);
        args.push_back(minVal);
        args.push_back(maxVal);
        builtin_math_clamp(args);
    }
    else if (lowerCmd == "gcd") {
        string a, b;
        ss >> a >> b;
        vector<string> args;
        args.push_back(a);
        args.push_back(b);
        builtin_math_gcd(args);
    }
    else if (lowerCmd == "lcm") {
        string a, b;
        ss >> a >> b;
        vector<string> args;
        args.push_back(a);
        args.push_back(b);
        builtin_math_lcm(args);
    }
    else if (lowerCmd == "factorial") {
        string n;
        ss >> n;
        vector<string> args;
        args.push_back(n);
        builtin_math_factorial(args);
    }
    else if (lowerCmd == "fibonacci") {
        string n;
        ss >> n;
        vector<string> args;
        args.push_back(n);
        builtin_math_fibonacci(args);
    }
    else if (lowerCmd == "is_prime") {
        string n;
        ss >> n;
        vector<string> args;
        args.push_back(n);
        builtin_math_is_prime(args);
    }
    else if (lowerCmd == "lerp") {
        string a, b, t;
        ss >> a >> b >> t;
        vector<string> args;
        args.push_back(a);
        args.push_back(b);
        args.push_back(t);
        builtin_math_lerp(args);
    }
    else if (lowerCmd == "floor") {
        string x;
        ss >> x;
        vector<string> args;
        args.push_back(x);
        builtin_math_floor(args);
    }
    else if (lowerCmd == "ceil") {
        string x;
        ss >> x;
        vector<string> args;
        args.push_back(x);
        builtin_math_ceil(args);
    }
    else if (lowerCmd == "round") {
        string x;
        ss >> x;
        vector<string> args;
        args.push_back(x);
        builtin_math_round(args);
    }

    // ============================================================
    // FILE FUNCTIONS
    // ============================================================
    else if (lowerCmd == "file_read") {
        string filename;
        ss >> filename;
        vector<string> args;
        args.push_back(filename);
        builtin_file_read(args);
    }
    else if (lowerCmd == "file_write") {
        string filename, content;
        ss >> filename >> content;
        vector<string> args;
        args.push_back(filename);
        args.push_back(content);
        builtin_file_write(args);
    }
    else if (lowerCmd == "file_append") {
        string filename, content;
        ss >> filename >> content;
        vector<string> args;
        args.push_back(filename);
        args.push_back(content);
        builtin_file_append(args);
    }
    else if (lowerCmd == "file_exists") {
        string filename;
        ss >> filename;
        vector<string> args;
        args.push_back(filename);
        builtin_file_exists(args);
    }
    else if (lowerCmd == "file_size") {
        string filename;
        ss >> filename;
        vector<string> args;
        args.push_back(filename);
        builtin_file_size(args);
    }
    else if (lowerCmd == "file_delete") {
        string filename;
        ss >> filename;
        vector<string> args;
        args.push_back(filename);
        builtin_file_delete(args);
    }
    else if (lowerCmd == "file_copy") {
        string src, dst;
        ss >> src >> dst;
        vector<string> args;
        args.push_back(src);
        args.push_back(dst);
        builtin_file_copy(args);
    }
    else if (lowerCmd == "file_move") {
        string src, dst;
        ss >> src >> dst;
        vector<string> args;
        args.push_back(src);
        args.push_back(dst);
        builtin_file_move(args);
    }
    else if (lowerCmd == "file_list") {
        string path;
        ss >> path;
        vector<string> args;
        args.push_back(path);
        builtin_file_list(args);
    }
    
    // ============================================================
    // SYSTEM FUNCTIONS
    // ============================================================
    else if (lowerCmd == "system") {
        string cmd;
        getline(ss, cmd);
        cmd = trim(cmd);
        vector<string> args;
        args.push_back(cmd);
        builtin_system(args);
    }
    else if (lowerCmd == "debug") {
        string mode;
        ss >> mode;
        vector<string> args;
        args.push_back(mode);
        builtin_debug(args);
    }
    else if (lowerCmd == "trace") {
        string mode;
        ss >> mode;
        vector<string> args;
        args.push_back(mode);
        builtin_trace(args);
    }
    else if (lowerCmd == "quiet") {
        string mode;
        ss >> mode;
        vector<string> args;
        args.push_back(mode);
        builtin_quiet(args);
    }
    else if (lowerCmd == "warnings") {
        string mode;
        ss >> mode;
        vector<string> args;
        args.push_back(mode);
        builtin_warnings(args);
    }
    else if (lowerCmd == "color_output") {
        string mode;
        ss >> mode;
        vector<string> args;
        args.push_back(mode);
        builtin_color_output(args);
    }
    else if (lowerCmd == "time") {
        builtin_time(vector<string>());
    }
    else if (lowerCmd == "clock") {
        builtin_clock(vector<string>());
    }

    // ============================================================
    // LET / CONST / DECLARE VARIABLE
    // ============================================================
    else if (lowerCmd == "let") {
        string var, eq, expr;
        ss >> var >> eq;
        getline(ss, expr);
        expr = trim(expr);
        if (isValidIdentifier(var)) {
            setVariable(var, expr);
        }
    }
    else if (lowerCmd == "const") {
        string var, eq, expr;
        ss >> var >> eq;
        getline(ss, expr);
        expr = trim(expr);
        if (isValidIdentifier(var)) {
            setVariable(var, expr);
            constMap[var] = 1;
        }
    }
    else if (lowerCmd == "inc") {
        string var;
        ss >> var;
        if (intVars.count(var)) intVars[var]++;
        else if (doubleVars.count(var)) doubleVars[var]++;
    }
    else if (lowerCmd == "dec") {
        string var;
        ss >> var;
        if (intVars.count(var)) intVars[var]--;
        else if (doubleVars.count(var)) doubleVars[var]--;
    }
    else if (lowerCmd == "delete") {
        string var;
        ss >> var;
        intVars.erase(var);
        strVars.erase(var);
        doubleVars.erase(var);
        boolVars.erase(var);
        intArrays.erase(var);
        strArrays.erase(var);
        doubleArrays.erase(var);
        constMap.erase(var);
    }
    else if (lowerCmd == "type" || lowerCmd == "typeof") {
        string var;
        ss >> var;
        if (intVars.count(var)) cout << "int" << endl;
        else if (doubleVars.count(var)) cout << "float" << endl;
        else if (strVars.count(var)) cout << "string" << endl;
        else if (boolVars.count(var)) cout << "bool" << endl;
        else if (intArrays.count(var)) cout << "int[]" << endl;
        else if (strArrays.count(var)) cout << "string[]" << endl;
        else if (doubleArrays.count(var)) cout << "float[]" << endl;
        else if (dictionaries.count(var)) cout << "dict" << endl;
        else cout << "null" << endl;
    }
    
    // ============================================================
    // SET VARIABLE
    // ============================================================
    else if (lowerCmd == "set") {
        string var, eq, expr;
        ss >> var >> eq;
        getline(ss, expr);
        expr = trim(expr);
        setVariable(var, expr);
    }
    else if (l.find('=') != string::npos &&
             l.find("+=") == string::npos && l.find("-=") == string::npos &&
             l.find("*=") == string::npos && l.find("/=") == string::npos &&
             l.find("%=") == string::npos &&
             lowerCmd != "if" && lowerCmd != "elif" && lowerCmd != "else" &&
             lowerCmd != "while" && lowerCmd != "for" && lowerCmd != "forstep" &&
             lowerCmd != "repeat" && lowerCmd != "func" && lowerCmd != "return") {
        size_t eqPos = l.find('=');
        string var = trim(l.substr(0, eqPos));
        string expr = trim(l.substr(eqPos + 1));
        setVariable(var, expr);
    }
    
    // ============================================================
    // SHORTHAND ASSIGNMENTS
    // ============================================================
    else if (l.find("+=") != string::npos) {
        size_t pos = l.find("+=");
        string var = trim(l.substr(0, pos));
        string expr = trim(l.substr(pos + 2));
        if (intVars.count(var)) {
            intVars[var] += (int)evaluateExpression(expr);
            doubleVars[var] = intVars[var];
        } else if (doubleVars.count(var)) {
            doubleVars[var] += evaluateExpression(expr);
            intVars[var] = (int)doubleVars[var];
        } else if (strVars.count(var)) {
            strVars[var] += getValueAsString(expr);
        }
    }
    else if (l.find("-=") != string::npos) {
        size_t pos = l.find("-=");
        string var = trim(l.substr(0, pos));
        string expr = trim(l.substr(pos + 2));
        if (intVars.count(var)) {
            intVars[var] -= (int)evaluateExpression(expr);
            doubleVars[var] = intVars[var];
        } else if (doubleVars.count(var)) {
            doubleVars[var] -= evaluateExpression(expr);
            intVars[var] = (int)doubleVars[var];
        }
    }
    else if (l.find("*=") != string::npos) {
        size_t pos = l.find("*=");
        string var = trim(l.substr(0, pos));
        string expr = trim(l.substr(pos + 2));
        if (intVars.count(var)) {
            intVars[var] *= (int)evaluateExpression(expr);
            doubleVars[var] = intVars[var];
        } else if (doubleVars.count(var)) {
            doubleVars[var] *= evaluateExpression(expr);
            intVars[var] = (int)doubleVars[var];
        }
    }
    else if (l.find("/=") != string::npos) {
        size_t pos = l.find("/=");
        string var = trim(l.substr(0, pos));
        string expr = trim(l.substr(pos + 2));
        double val = evaluateExpression(expr);
        if (val != 0) {
            if (intVars.count(var)) {
                intVars[var] /= (int)val;
                doubleVars[var] = intVars[var];
            } else if (doubleVars.count(var)) {
                doubleVars[var] /= val;
                intVars[var] = (int)doubleVars[var];
            }
        }
    }
    else if (l.find("%=") != string::npos) {
        size_t pos = l.find("%=");
        string var = trim(l.substr(0, pos));
        string expr = trim(l.substr(pos + 2));
        double val = evaluateExpression(expr);
        if (val != 0) {
            if (intVars.count(var)) {
                intVars[var] = intVars[var] % (int)val;
                doubleVars[var] = intVars[var];
            } else if (doubleVars.count(var)) {
                doubleVars[var] = fmod(doubleVars[var], val);
                intVars[var] = (int)doubleVars[var];
            }
        }
    }
    // x++ and x-- : increment/decrement shorthand (equivalent to x = x + 1 / x = x - 1)
    else if (l.length() >= 2 && l.substr(l.length() - 2) == "++") {
        string var = trim(l.substr(0, l.length() - 2));
        if (intVars.count(var)) {
            intVars[var]++;
            doubleVars[var] = intVars[var];
        } else if (doubleVars.count(var)) {
            doubleVars[var]++;
            intVars[var] = (int)doubleVars[var];
        }
    }
    else if (l.length() >= 2 && l.substr(l.length() - 2) == "--") {
        string var = trim(l.substr(0, l.length() - 2));
        if (intVars.count(var)) {
            intVars[var]--;
            doubleVars[var] = intVars[var];
        } else if (doubleVars.count(var)) {
            doubleVars[var]--;
            intVars[var] = (int)doubleVars[var];
        }
    }
    
    // ============================================================
    // ARRAY INDEX ASSIGNMENT
    // ============================================================
    else if (l.find('[') != string::npos && l.find('=') != string::npos &&
             lowerCmd != "if" && lowerCmd != "elif" && lowerCmd != "else" &&
             lowerCmd != "while" && lowerCmd != "for" && lowerCmd != "forstep" &&
             lowerCmd != "repeat" && lowerCmd != "func" && lowerCmd != "return") {
        size_t arrPos = l.find('[');
        size_t endPos = l.find(']', arrPos);
        size_t eqPos = l.find('=', endPos);
        if (arrPos != string::npos && endPos != string::npos && eqPos != string::npos) {
            string arrName = trim(l.substr(0, arrPos));
            string indexStr = trim(l.substr(arrPos + 1, endPos - arrPos - 1));
            string expr = trim(l.substr(eqPos + 1));
            int index = (int)evaluateExpression(indexStr);
            
            if (intArrays.count(arrName) && index >= 0 && index < (int)intArrays[arrName].size()) {
                intArrays[arrName][index] = (int)evaluateExpression(expr);
            } else if (strArrays.count(arrName) && index >= 0 && index < (int)strArrays[arrName].size()) {
                strArrays[arrName][index] = getValueAsString(expr);
            } else if (doubleArrays.count(arrName) && index >= 0 && index < (int)doubleArrays[arrName].size()) {
                doubleArrays[arrName][index] = evaluateExpression(expr);
            } else {
                printWarning("Array index out of bounds: " + arrName + "[" + to_string(index) + "]");
            }
        }
    }
    
    // ============================================================
    // IF STATEMENT (FIXED)
    // ============================================================
    else if (lowerCmd == "if") {
        string condition;
        getline(ss, condition);
        condition = trim(condition);
        int ifLine = lineIndex;
        int endLine = findMatchingEnd(ifLine, "if", "endif");
        if (endLine == -1) {
            printError("Missing matching 'endif' for 'if' statement");
            lineIndex = (int)programLines.size();
            return;
        }

        // Collect the marker line for every branch (if/elif/else) that belongs to THIS if
        // statement (i.e. at nesting depth 0 relative to it), together with its condition.
        vector<int> markerLines;
        vector<string> conditions;
        vector<bool> isElseBranch;
        markerLines.push_back(ifLine);
        conditions.push_back(condition);
        isElseBranch.push_back(false);

        int depth = 0;
        for (int i = ifLine + 1; i < endLine; i++) {
            string nl = trim(programLines[i]);
            string nlLower = toLower(nl);
            if (startsWith(nlLower, "if ")) {
                depth++;
            } else if (nlLower == "endif" || nl == "end") {
                if (depth > 0) depth--;
            } else if (depth == 0 && startsWith(nlLower, "elif ")) {
                markerLines.push_back(i);
                conditions.push_back(trim(nl.substr(5)));
                isElseBranch.push_back(false);
            } else if (depth == 0 && nlLower == "else") {
                markerLines.push_back(i);
                conditions.push_back("");
                isElseBranch.push_back(true);
            }
        }

        // Evaluate branches in order and execute only the first one that matches.
        for (int k = 0; k < (int)markerLines.size(); k++) {
            bool matched = isElseBranch[k] || evaluateCondition(conditions[k]);
            if (matched) {
                int bodyStart = markerLines[k] + 1;
                int bodyEnd = (k + 1 < (int)markerLines.size()) ? markerLines[k + 1] : endLine;
                executeBlock(bodyStart, bodyEnd);
                break;
            }
        }

        lineIndex = endLine;
    }
    
    // ============================================================
    // WHILE LOOP (FIXED)
    // ============================================================
    else if (lowerCmd == "while") {
        string condition;
        getline(ss, condition);
        condition = trim(condition);
        int startLine = lineIndex;
        int endLine = findMatchingEnd(lineIndex, "while", "endwhile");
        if (endLine == -1) {
            printError("Missing matching 'endwhile' for 'while' statement");
            lineIndex = (int)programLines.size();
            return;
        }
        int iterations = 0;
        
        g_loopDepth++;
        while (evaluateCondition(condition) && iterations < MAX_LOOP_ITERATIONS) {
            iterations++;
            executeBlock(startLine + 1, endLine);
            bool didBreak = g_breakFlag;
            g_breakFlag = false;
            g_continueFlag = false;
            if (didBreak || g_returnFlag) break;
        }
        g_loopDepth--;
        if (iterations >= MAX_LOOP_ITERATIONS) {
            printWarning("While loop exceeded maximum iterations");
        }
        lineIndex = endLine;
    }
    
    // ============================================================
    // FOR LOOP (FIXED)
    // ============================================================
    else if (lowerCmd == "for") {
        string var, eq, startStr, to, endStr;
        ss >> var >> eq >> startStr >> to >> endStr;
        double start = evaluateExpression(startStr);
        double end = evaluateExpression(endStr);
        int startLine = lineIndex;
        int endLine = findMatchingEnd(lineIndex, "for", "endfor");
        if (endLine == -1) {
            printError("Missing matching 'endfor' for 'for' statement");
            lineIndex = (int)programLines.size();
            return;
        }
        int step = (start <= end) ? 1 : -1;
        int iterations = 0;
        
        g_loopDepth++;
        for (double i = start; (step > 0) ? (i <= end) : (i >= end); i += step) {
            iterations++;
            if (iterations > MAX_LOOP_ITERATIONS) break;
            intVars[var] = (int)i;
            doubleVars[var] = i;
            executeBlock(startLine + 1, endLine);
            bool didBreak = g_breakFlag;
            g_breakFlag = false;
            g_continueFlag = false;
            if (didBreak || g_returnFlag) break;
        }
        g_loopDepth--;
        if (iterations > MAX_LOOP_ITERATIONS) {
            printWarning("For loop exceeded maximum iterations");
        }
        lineIndex = endLine;
    }
    
    // ============================================================
    // FOR STEP LOOP
    // ============================================================
    else if (lowerCmd == "forstep") {
        string var, eq, startStr, to, endStr, stepStr;
        ss >> var >> eq >> startStr >> to >> endStr >> stepStr;
        double start = evaluateExpression(startStr);
        double end = evaluateExpression(endStr);
        double step = evaluateExpression(stepStr);
        int startLine = lineIndex;
        int endLine = findMatchingEnd(lineIndex, "forstep", "endfor");
        if (endLine == -1) {
            printError("Missing matching 'endfor' for 'forstep' statement");
            lineIndex = (int)programLines.size();
            return;
        }
        int iterations = 0;
        
        if (step == 0) step = 1;
        g_loopDepth++;
        for (double i = start; (step > 0) ? (i <= end) : (i >= end); i += step) {
            iterations++;
            if (iterations > MAX_LOOP_ITERATIONS) break;
            intVars[var] = (int)i;
            doubleVars[var] = i;
            executeBlock(startLine + 1, endLine);
            bool didBreak = g_breakFlag;
            g_breakFlag = false;
            g_continueFlag = false;
            if (didBreak || g_returnFlag) break;
        }
        g_loopDepth--;
        if (iterations > MAX_LOOP_ITERATIONS) {
            printWarning("Forstep loop exceeded maximum iterations");
        }
        lineIndex = endLine;
    }
    
    // ============================================================
    // FOREACH LOOP
    // ============================================================
    else if (lowerCmd == "foreach") {
        string var, inKeyword, collection;
        ss >> var >> inKeyword >> collection;
        if (toLower(inKeyword) != "in") {
            printError("foreach syntax: foreach var in collection");
            lineIndex = (int)programLines.size();
            return;
        }
        int startLine = lineIndex;
        int endLine = findMatchingEnd(lineIndex, "foreach", "endforeach");
        if (endLine == -1) {
            printError("Missing matching 'endforeach' for 'foreach' statement");
            lineIndex = (int)programLines.size();
            return;
        }
        
        vector<string> items;
        if (intArrays.count(collection)) {
            for (int i = 0; i < (int)intArrays[collection].size(); i++) {
                items.push_back(to_string(intArrays[collection][i]));
            }
        } else if (doubleArrays.count(collection)) {
            for (int i = 0; i < (int)doubleArrays[collection].size(); i++) {
                items.push_back(to_string(doubleArrays[collection][i]));
            }
        } else if (strArrays.count(collection)) {
            for (int i = 0; i < (int)strArrays[collection].size(); i++) {
                items.push_back(strArrays[collection][i]);
            }
        } else {
            printError("Unknown collection for foreach: " + collection);
            lineIndex = (int)programLines.size();
            return;
        }
        
        int iterations = 0;
        g_loopDepth++;
        for (int i = 0; i < (int)items.size(); i++) {
            iterations++;
            if (iterations > MAX_LOOP_ITERATIONS) break;
            setVariable(var, items[i]);
            executeBlock(startLine + 1, endLine);
            bool didBreak = g_breakFlag;
            g_breakFlag = false;
            g_continueFlag = false;
            if (didBreak || g_returnFlag) break;
        }
        g_loopDepth--;
        if (iterations > MAX_LOOP_ITERATIONS) {
            printWarning("Foreach loop exceeded maximum iterations");
        }
        lineIndex = endLine;
    }
    
    // ============================================================
    // REPEAT LOOP
    // ============================================================
    else if (lowerCmd == "repeat") {
        string nStr, times;
        ss >> nStr >> times;
        int n = (int)evaluateExpression(nStr);
        int startLine = lineIndex;
        int endLine = findMatchingEnd(lineIndex, "repeat", "endrepeat");
        if (endLine == -1) {
            printError("Missing matching 'endrepeat' for 'repeat' statement");
            lineIndex = (int)programLines.size();
            return;
        }
        int iterations = 0;
        
        g_loopDepth++;
        for (int i = 0; i < n; i++) {
            iterations++;
            if (iterations > MAX_LOOP_ITERATIONS) break;
            executeBlock(startLine + 1, endLine);
            bool didBreak = g_breakFlag;
            g_breakFlag = false;
            g_continueFlag = false;
            if (didBreak || g_returnFlag) break;
        }
        g_loopDepth--;
        if (iterations > MAX_LOOP_ITERATIONS) {
            printWarning("Repeat loop exceeded maximum iterations");
        }
        lineIndex = endLine;
    }
    
    // ============================================================
    // BREAK (FIXED)
    // ============================================================
    else if (lowerCmd == "break") {
        if (g_loopDepth <= 0) {
            printWarning("Break not inside a loop");
        } else {
            g_breakFlag = true;
        }
    }
    
    // ============================================================
    // CONTINUE (FIXED)
    // ============================================================
    else if (lowerCmd == "continue") {
        if (g_loopDepth <= 0) {
            printWarning("Continue not inside a loop");
        } else {
            g_continueFlag = true;
        }
    }
    
    // ============================================================
    // FUNCTION DEFINITION (FIXED)
    // ============================================================
    else if (lowerCmd == "func") {
        string funcName;
        ss >> funcName;
        size_t openParen = funcName.find('(');
        if (openParen != string::npos) {
            size_t closeParen = funcName.find(')', openParen);
            string paramsStr = funcName.substr(openParen + 1, closeParen - openParen - 1);
            funcName = funcName.substr(0, openParen);
            
            vector<string> paramNames;
            if (!paramsStr.empty()) {
                paramNames = splitString(paramsStr, ",");
                for (int i = 0; i < (int)paramNames.size(); i++) {
                    paramNames[i] = trim(paramNames[i]);
                }
            }
            
            int startLine = lineIndex;
            int endLine = findMatchingEnd(lineIndex, "func", "endfunc");
            
            functions[funcName] = [startLine, endLine, paramNames](vector<string> params) -> string {
                // Save current variables (so locals/params don't leak into the caller's scope)
                IntVarMap oldInts = intVars;
                StrVarMap oldStrs = strVars;
                DoubleVarMap oldDoubles = doubleVars;
                BoolVarMap oldBools = boolVars;
                IntArrayMap oldIntArrays = intArrays;
                StrArrayMap oldStrArrays = strArrays;
                DoubleArrayMap oldDoubleArrays = doubleArrays;
                
                // Set parameters
                for (int i = 0; i < (int)paramNames.size() && i < (int)params.size(); i++) {
                    setVariable(paramNames[i], params[i]);
                }
                
                // Execute function body. executeBlock() understands nested if/while/for/repeat
                // blocks (unlike a flat line-by-line scan), and stops the instant a "return"
                // statement raises g_returnFlag -- from any nesting depth inside the function.
                int savedLine = lineIndex;
                bool savedReturnFlag = g_returnFlag;
                string savedReturnValue = g_returnValueStr;
                g_returnFlag = false;
                g_returnValueStr = "";
                
                executeBlock(startLine + 1, endLine);
                
                string result = g_returnFlag ? g_returnValueStr : "";
                lineIndex = savedLine;
                g_returnFlag = savedReturnFlag;
                g_returnValueStr = savedReturnValue;
                
                // Restore variables
                intVars = oldInts;
                strVars = oldStrs;
                doubleVars = oldDoubles;
                boolVars = oldBools;
                intArrays = oldIntArrays;
                strArrays = oldStrArrays;
                doubleArrays = oldDoubleArrays;
                
                return result;
            };
            
            lineIndex = endLine;
        } else {
            int startLine = lineIndex;
            int endLine = findMatchingEnd(lineIndex, "func", "endfunc");
            
            functions[funcName] = [startLine, endLine](vector<string> params) -> string {
                IntVarMap oldInts = intVars;
                StrVarMap oldStrs = strVars;
                DoubleVarMap oldDoubles = doubleVars;
                BoolVarMap oldBools = boolVars;
                IntArrayMap oldIntArrays = intArrays;
                StrArrayMap oldStrArrays = strArrays;
                DoubleArrayMap oldDoubleArrays = doubleArrays;
                
                for (int i = 0; i < (int)params.size(); i++) {
                    string p = params[i];
                    setVariable("arg" + to_string(i), p);
                }
                
                int savedLine = lineIndex;
                bool savedReturnFlag = g_returnFlag;
                string savedReturnValue = g_returnValueStr;
                g_returnFlag = false;
                g_returnValueStr = "";
                
                executeBlock(startLine + 1, endLine);
                
                string result = g_returnFlag ? g_returnValueStr : "";
                lineIndex = savedLine;
                g_returnFlag = savedReturnFlag;
                g_returnValueStr = savedReturnValue;
                
                intVars = oldInts;
                strVars = oldStrs;
                doubleVars = oldDoubles;
                boolVars = oldBools;
                intArrays = oldIntArrays;
                strArrays = oldStrArrays;
                doubleArrays = oldDoubleArrays;
                
                return result;
            };
            
            lineIndex = endLine;
        }
    }
    
    // ============================================================
    // CALL FUNCTION (FIXED)
    // ============================================================
    else if (lowerCmd == "call") {
        // Parsed manually (not via stringstream >>) so nested calls containing
        // spaces, e.g. "call add(call add(2,3), 10)", parse correctly -- see
        // evalCallExpr for the matching rationale.
        string rest;
        getline(ss, rest);
        rest = trim(rest);
        size_t openParen = rest.find('(');
        string funcName;
        vector<string> args;
        if (openParen != string::npos) {
            funcName = trim(rest.substr(0, openParen));
            int depth = 1;
            size_t i = openParen + 1;
            size_t argsStart = i;
            for (; i < rest.length() && depth > 0; i++) {
                if (rest[i] == '(') depth++;
                else if (rest[i] == ')') depth--;
            }
            string argsStr = rest.substr(argsStart, (i - 1) - argsStart);
            if (!trim(argsStr).empty()) {
                args = splitArgsTopLevel(argsStr);
                for (int j = 0; j < (int)args.size(); j++) args[j] = evalArgToken(args[j]);
            }
        } else {
            stringstream rs(rest);
            rs >> funcName;
            string arg;
            while (rs >> arg) args.push_back(evalArgToken(arg));
        }
        if (functions.count(funcName)) {
            functions[funcName](args);
        } else {
            printError("Function not found: " + funcName);
        }
    }
    
    // ============================================================
    // RETURN (FIXED)
    // ============================================================
    else if (lowerCmd == "return") {
        string val;
        getline(ss, val);
        val = trim(val);
        if (!val.empty() && toLower(val).find("call") != string::npos) {
            // Resolve any "call funcName(...)" occurring anywhere in the return
            // expression first (handles both a bare "return call foo()" and a
            // call embedded in a larger expression like "return n * call f(n-1)").
            val = trim(substituteCallExprs(val));
        }
        if (val.empty()) {
            g_returnValueStr = "";
        } else if (isCallExpr(val)) {
            // "return call foo(...)" -- evaluate the (possibly nested) call and
            // pass its already Mini-formatted result straight through. Fixes
            // Bug 1 (nested function calls returning 0 instead of the real value).
            g_returnValueStr = evalCallExpr(val);
        } else if ((val[0] == '[' && val[val.length()-1] == ']')) {
            // Array literal, e.g. "return [1,2,3]" -- pass through as-is; the
            // caller side (setVariable) already knows how to parse "[...]"
            // literals into a real array. Fixes Bug 4.
            g_returnValueStr = val;
        } else if (intArrays.count(val) || strArrays.count(val) || doubleArrays.count(val)) {
            // "return someArrayVar" -- format it as a "[...]" literal so the
            // caller can parse it the same way. Fixes Bug 4.
            g_returnValueStr = getValueAsString(val);
        } else if (val[0] == '"' && val.length() >= 2 && val[val.length()-1] == '"') {
            // String literal: keep the quotes so the value round-trips through
            // setVariable()/print() exactly like any other string literal.
            g_returnValueStr = val;
        } else if (strVars.count(val) && !intVars.count(val) && !doubleVars.count(val) && !boolVars.count(val)) {
            // A plain variable name that holds a string.
            g_returnValueStr = "\"" + strVars[val] + "\"";
        } else if (val == "true" || val == "TRUE" || val == "yes" ||
                   val == "false" || val == "FALSE" || val == "no") {
            g_returnValueStr = (val == "true" || val == "TRUE" || val == "yes") ? "true" : "false";
        } else if (looksLikeComparisonExpr(val) ||
                   val.find("&&") != string::npos || val.find("||") != string::npos) {
            // Boolean expression, e.g. "return x == 5". Fixes Bug 3.
            g_returnValueStr = evaluateCondition(val) ? "true" : "false";
        } else if (looksLikeArithmeticExpr(val) || isNumber(val) ||
                   intVars.count(val) || doubleVars.count(val) || boolVars.count(val)) {
            double result = evalExprForPrint(val);
            if (result == (long long)result) {
                g_returnValueStr = to_string((long long)result);
            } else {
                ostringstream oss;
                oss << result;
                g_returnValueStr = oss.str();
            }
        } else {
            // Fallback: treat as a bare string so unrecognized tokens are not lost.
            g_returnValueStr = "\"" + val + "\"";
        }
        // Signal the return; executeBlock() (which runs the function body) sees this
        // flag and unwinds immediately, out of any nested if/while/for blocks too.
        g_returnFlag = true;
    }
    
    // ============================================================
    // INCLUDE
    // ============================================================
    else if (lowerCmd == "include") {
        string filename;
        ss >> filename;
        filename = getValueAsString(filename);
        if (fileExists(filename)) {
            vector<string> includeLines;
            ifstream file(filename.c_str());
            string line;
            while (getline(file, line)) {
                includeLines.push_back(line);
            }
            file.close();
            programLines.insert(programLines.begin() + lineIndex + 1, includeLines.begin(), includeLines.end());
        } else {
            printError("Include file not found: " + filename);
        }
    }
    
    // ============================================================
    // VARS
    // ============================================================
    else if (lowerCmd == "vars") {
        cout << colorize("═══ INTEGER VARIABLES ═══", COLOR_YELLOW) << endl;
        for (map<string, int>::iterator it = intVars.begin(); it != intVars.end(); ++it) {
            if (constMap.count(it->first)) {
                cout << "  const " << it->first << " = " << it->second << " (int)" << endl;
            } else {
                cout << "  " << it->first << " = " << it->second << " (int)" << endl;
            }
        }
        cout << colorize("═══ FLOAT VARIABLES ═══", COLOR_YELLOW) << endl;
        for (map<string, double>::iterator it = doubleVars.begin(); it != doubleVars.end(); ++it) {
            if (!intVars.count(it->first) && !systemVariables.count(it->first)) {
                if (constMap.count(it->first)) {
                    cout << "  const " << it->first << " = " << it->second << " (float)" << endl;
                } else {
                    cout << "  " << it->first << " = " << it->second << " (float)" << endl;
                }
            }
        }
        cout << colorize("═══ STRING VARIABLES ═══", COLOR_YELLOW) << endl;
        for (map<string, string>::iterator it = strVars.begin(); it != strVars.end(); ++it) {
            if (!systemVariables.count(it->first)) {
                if (constMap.count(it->first)) {
                    cout << "  const " << it->first << " = \"" << it->second << "\" (string)" << endl;
                } else {
                    cout << "  " << it->first << " = \"" << it->second << "\" (string)" << endl;
                }
            }
        }
        cout << colorize("═══ BOOLEAN VARIABLES ═══", COLOR_YELLOW) << endl;
        for (map<string, bool>::iterator it = boolVars.begin(); it != boolVars.end(); ++it) {
            if (!intVars.count(it->first) && !strVars.count(it->first) && !doubleVars.count(it->first)) {
                if (constMap.count(it->first)) {
                    cout << "  const " << it->first << " = " << (it->second ? "true" : "false") << " (bool)" << endl;
                } else {
                    cout << "  " << it->first << " = " << (it->second ? "true" : "false") << " (bool)" << endl;
                }
            }
        }
        cout << colorize("═══ INTEGER ARRAYS ═══", COLOR_YELLOW) << endl;
        for (map<string, vector<int>>::iterator it = intArrays.begin(); it != intArrays.end(); ++it) {
            cout << "  " << it->first << " = [";
            for (int i = 0; i < (int)it->second.size(); i++) {
                if (i > 0) cout << ", ";
                cout << it->second[i];
            }
            cout << "] (int[])" << endl;
        }
        cout << colorize("═══ FLOAT ARRAYS ═══", COLOR_YELLOW) << endl;
        for (map<string, vector<double>>::iterator it = doubleArrays.begin(); it != doubleArrays.end(); ++it) {
            cout << "  " << it->first << " = [";
            for (int i = 0; i < (int)it->second.size(); i++) {
                if (i > 0) cout << ", ";
                cout << it->second[i];
            }
            cout << "] (float[])" << endl;
        }
        cout << colorize("═══ STRING ARRAYS ═══", COLOR_YELLOW) << endl;
        for (map<string, vector<string>>::iterator it = strArrays.begin(); it != strArrays.end(); ++it) {
            cout << "  " << it->first << " = [";
            for (int i = 0; i < (int)it->second.size(); i++) {
                if (i > 0) cout << ", ";
                cout << "\"" << it->second[i] << "\"";
            }
            cout << "] (string[])" << endl;
        }
    }
    
    // ============================================================
    // CLEAR_VARS
    // ============================================================
    else if (lowerCmd == "clear_vars") {
        intVars.clear();
        strVars.clear();
        doubleVars.clear();
        boolVars.clear();
        intArrays.clear();
        strArrays.clear();
        doubleArrays.clear();
        constMap.clear();
        initSystemVariables();
        cout << "All variables cleared." << endl;
    }
    
    // ============================================================
    // UNKNOWN COMMAND
    // ============================================================
    else if (!lowerCmd.empty() && lowerCmd != "endif" && lowerCmd != "end" &&
             lowerCmd != "endfunc" && lowerCmd != "else" && lowerCmd != "endwhile" &&
             lowerCmd != "endfor" && lowerCmd != "endrepeat" && lowerCmd != "endforeach" && lowerCmd != "elif") {
        printWarning("Unknown command: " + cmd);
    }
}

// ============================================================================================
//                                    EXECUTE BLOCK
// ============================================================================================
// Executes every statement in program lines [start, end) using the same "trampoline" pattern
// as runProgram(): each line is executed with the global lineIndex pointing at it, so that any
// nested control-flow statement (if/elif/else, while, for, forstep, repeat) can correctly find
// its own matching end-keyword and advance lineIndex past its own body. This ensures nested
// blocks are genuinely executed (condition evaluated, single branch chosen) rather than merely
// scanned over. It also stops immediately if a break/continue signal has been raised, so those
// signals propagate correctly out through any number of nested if-blocks to the enclosing loop.
void executeBlock(int start, int end) {
    int idx = start;
    while (idx < end) {
        if (g_breakFlag || g_continueFlag || g_returnFlag) return;
        int oldIdx = idx;
        lineIndex = idx;
        const string& line = programLines[idx];
        string stripped = stripComments(line);
        if (!stripped.empty() && stripped[0] != ';') {
            executeLine(line);
        }
        if (g_breakFlag || g_continueFlag || g_returnFlag) return;
        idx = lineIndex;
        if (idx == oldIdx) idx++;
    }
}


// ============================================================================================
//                                    RUN PROGRAM
// ============================================================================================
void runProgram() {
    programStartTime = chrono::steady_clock::now();
    lineIndex = 0;
    totalLines = (int)programLines.size();
    initSystemVariables();
    
    if (!quietMode) {
        printInfo("Starting program execution...");
    }
    if (debugMode) printDebug("Debug mode enabled");
    if (traceMode) printDebug("Trace mode enabled");
    
    while (lineIndex < (int)programLines.size()) {
		int oldLine = lineIndex;
		
        string line = programLines[lineIndex];
        // Skip empty lines and comments
        string stripped = stripComments(line);
		
        if (!stripped.empty() && stripped[0] != ';') {
            executeLine(line);
        }
		if (lineIndex == oldLine)
			lineIndex++;
    }
    
    auto endTime = chrono::steady_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(endTime - programStartTime);
    executionTime = duration.count();
    
    if (!quietMode) {
        printInfo("Program execution completed.");
        printInfo("Lines executed: " + to_string(totalLines));
        printInfo("Execution time: " + formatDuration(executionTime));
        printInfo("Errors: " + to_string(totalErrors));
        printInfo("Warnings: " + to_string(totalWarnings));
    }
}

// ============================================================================================
//                                    MAIN
// ============================================================================================
int main(int argc, char* argv[]) {
    srand((unsigned int)time(NULL));
    initSystemVariables();
    
    setWindowTitle("Mini Language");
    colorOutput = true;
    quietMode = true;
    
    cout << colorize("MINI LANGUAGE", COLOR_BRIGHT_CYAN) << endl;
    cout << colorize("Type 'help' for commands, 'exit' to quit", COLOR_BRIGHT_CYAN) << endl;
    cout << endl;
    
    if (argc > 1) {
        string inputFile = argv[1];
        if (inputFile == "-h" || inputFile == "--help") {
            builtin_help(vector<string>());
            return 0;
        }
        if (inputFile == "-v" || inputFile == "--version") {
            cout << "Mini Language" << endl;
            cout << "Author: " << AUTHOR_NAME << endl;
            cout << "Copyright: " << COPYRIGHT_YEAR << endl;
            return 0;
        }
        
        if (fileExists(inputFile)) {
            ifstream file(inputFile.c_str());
            string line;
            while (getline(file, line)) {
                programLines.push_back(line);
            }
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
            cout << colorize("MINI LANGUAGE", COLOR_BRIGHT_CYAN) << endl;
            cout << colorize("", COLOR_BRIGHT_CYAN) << endl;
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
                while (getline(file, line)) {
                    programLines.push_back(line);
                }
                file.close();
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
    
    return 0;
}