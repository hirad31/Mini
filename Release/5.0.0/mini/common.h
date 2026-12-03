#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <unordered_map>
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
#include <filesystem>
#include <cstdint>

#ifdef _WIN32
// Prevent Win32 min/max macros from corrupting std::min/std::max and calls
// throughout the interpreter. This is a common source of dozens of MinGW errors.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <conio.h>
#include <direct.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <io.h>
#else
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <dlfcn.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#endif

using namespace std;

// ============================================================================================
//                                    VERSION
// ============================================================================================
#include "version.h"

// ============================================================================================
//                                    CONSTANTS
// ============================================================================================
#define MAX_LINE_LENGTH 8192
#define MAX_VARIABLES 100000
#define MAX_ARRAY_SIZE 1000000
#define MAX_STR_LENGTH 1000000
#define MAX_FUNCTIONS 10000
#define MAX_PROGRAM_SIZE 1000000
#define MAX_RECURSION_DEPTH 2000
#define MAX_INCLUDE_DEPTH 50
#define MAX_LOOP_ITERATIONS 10000000

// ============================================================================================
//                                    FORWARD DECLARATIONS
// ============================================================================================
double evaluateExpression(string expr);
bool evaluateCondition(const string& expr);
extern bool g_stopFlag;

// ============================================================================================
//                                    TYPE DEFINITIONS (using unordered_map for O(1) lookup)
// ============================================================================================
typedef unordered_map<string, int> IntVarMap;
typedef unordered_map<string, string> StrVarMap;
typedef unordered_map<string, double> DoubleVarMap;
typedef unordered_map<string, bool> BoolVarMap;
typedef unordered_map<string, vector<int>> IntArrayMap;
typedef unordered_map<string, vector<string>> StrArrayMap;
typedef unordered_map<string, vector<double>> DoubleArrayMap;
typedef unordered_map<string, map<string, int>> ObjectMap;
typedef unordered_map<string, map<string, string>> StrObjectMap;
typedef unordered_map<string, vector<int>> ListMap;
typedef unordered_map<string, vector<string>> StrListMap;
typedef unordered_map<string, pair<int, int>> RangeMap;
typedef unordered_map<string, vector<pair<string, string>>> DictMap;
typedef unordered_map<string, function<string(vector<string>)>> FunctionMap;
typedef unordered_map<string, function<string(vector<string>)>> StrFunctionMap;
typedef unordered_map<string, vector<function<void()>>> EventMap;
typedef unordered_map<string, vector<pair<string, string>>> MacroMap;
typedef unordered_map<string, vector<string>> IncludeMap;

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
    string type;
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
extern IntVarMap intVars;
extern StrVarMap strVars;
extern DoubleVarMap doubleVars;
extern BoolVarMap boolVars;
extern IntArrayMap intArrays;
extern StrArrayMap strArrays;
extern DoubleArrayMap doubleArrays;
extern ObjectMap objects;
extern StrObjectMap strObjects;
extern ListMap lists;
extern StrListMap strLists;
extern RangeMap ranges;
extern DictMap dictionaries;
extern FunctionMap functions;
extern StrFunctionMap strFunctions;
extern EventMap events;
extern MacroMap macros;
extern IncludeMap includes;

extern vector<string> programLines;
extern vector<string> includePaths;
extern vector<string> macroDefinitions;
extern vector<string> errorMessages;
extern vector<string> warningMessages;
extern vector<string> debugMessages;
extern vector<FunctionInfo> functionInfoList;
extern vector<Breakpoint> breakpoints;
extern vector<ProfilerInfo> profilerData;
extern vector<VariableInfo> variableHistory;
extern vector<DebugInfo> debugStack;
extern vector<LoopContext> loopStack;

extern map<string, int> labelMap;
extern map<string, int> constMap;
extern map<string, vector<string>> enumMap;
extern map<string, pair<int, int>> rangeMap;
extern map<string, vector<string>> typeMap;
extern unordered_map<string, bool> systemVariables;

extern int lineIndex;
extern int currentDepth;
extern int maxDepth;
extern int totalLines;
extern int totalFunctions;
extern int totalErrors;
extern int totalWarnings;
extern int recursionDepth;
extern int includeDepth;
extern bool g_breakFlag;
extern bool g_continueFlag;
extern bool g_returnFlag;
extern string g_returnValueStr;
extern int g_loopDepth;
extern int memoryUsed;
extern long long executionTime;

extern bool debugMode;
extern bool traceMode;
extern bool stepMode;
extern bool profileMode;
extern bool safeMode;
extern bool strictMode;
extern bool warningsMode;
extern bool optimizeMode;
extern bool colorOutput;
extern bool developerMode;
extern bool quietMode;
extern bool interactiveMode;
extern bool echoMode;
extern bool logMode;
extern bool historyMode;
extern bool autoComplete;
extern bool caseSensitive;

extern string currentFileName;
extern string currentFunctionName;
extern string currentDirectory;
extern string outputBuffer;
extern string errorBuffer;
extern string historyBuffer;
extern string inputBuffer;
extern string miniExecutablePath;

extern chrono::steady_clock::time_point programStartTime;
extern chrono::steady_clock::time_point functionStartTime;
