#include "values.h"
#include "errors.h"
#include "math_extra.h"
#include "builtins.h"

// ============================================================================================
//                                    GLOBAL VARIABLES DEFINITIONS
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
unordered_map<string, bool> systemVariables;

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
bool g_returnFlag = false;
bool g_stopFlag = false;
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
bool developerMode = false;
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
string miniExecutablePath = "";

chrono::steady_clock::time_point programStartTime;
chrono::steady_clock::time_point functionStartTime;

// ============================================================================================
//                                    SYSTEM VARIABLES INITIALIZATION
// ============================================================================================
void initSystemVariables() {
    systemVariables["PI"] = true;
    systemVariables["E"] = true;
    doubleVars["PI"] = 3.14159265358979323846;
    doubleVars["E"] = 2.71828182845904523536;

    systemVariables["random"] = true;
    systemVariables["rand_result"] = true;
    intVars["random"] = 0;
    intVars["rand_result"] = 0;
    doubleVars["random"] = 0.0;
    doubleVars["rand_result"] = 0.0;
    strVars["random"] = "";
    strVars["rand_result"] = "";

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

    systemVariables["key"] = true;
    intVars["key"] = 0;
    strVars["key"] = "";

    systemVariables["key_pressed"] = true;
    systemVariables["mouse_pressed"] = true;
    systemVariables["mouse_clicked"] = true;
    systemVariables["mouse_x"] = true;
    systemVariables["mouse_y"] = true;
    systemVariables["mouse_button"] = true;
    intVars["key_pressed"] = 0;
    boolVars["key_pressed"] = false;
    intVars["mouse_pressed"] = 0;
    boolVars["mouse_pressed"] = false;
    intVars["mouse_clicked"] = 0;
    boolVars["mouse_clicked"] = false;
    intVars["mouse_x"] = 0;
    intVars["mouse_y"] = 0;
    strVars["mouse_button"] = "";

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

    intVars["sin"] = 0; intVars["cos"] = 0; intVars["tan"] = 0;
    intVars["sqrt"] = 0; intVars["pow"] = 0; intVars["abs"] = 0;
    intVars["min"] = 0; intVars["max"] = 0; intVars["clamp"] = 0;
    intVars["gcd"] = 0; intVars["lcm"] = 0; intVars["factorial"] = 0;
    intVars["fibonacci"] = 0; intVars["is_prime"] = 0; intVars["lerp"] = 0;

    doubleVars["sin"] = 0.0; doubleVars["cos"] = 0.0; doubleVars["tan"] = 0.0;
    doubleVars["sqrt"] = 0.0; doubleVars["pow"] = 0.0; doubleVars["abs"] = 0.0;
    doubleVars["min"] = 0.0; doubleVars["max"] = 0.0; doubleVars["clamp"] = 0.0;
    doubleVars["gcd"] = 0.0; doubleVars["lcm"] = 0.0; doubleVars["factorial"] = 0.0;
    doubleVars["fibonacci"] = 0.0; doubleVars["is_prime"] = 0.0; doubleVars["lerp"] = 0.0;
    boolVars["is_prime"] = false;

    systemVariables["floor"] = true;
    systemVariables["ceil"] = true;
    systemVariables["round"] = true;
    intVars["floor"] = 0; intVars["ceil"] = 0; intVars["round"] = 0;
    doubleVars["floor"] = 0.0; doubleVars["ceil"] = 0.0; doubleVars["round"] = 0.0;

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
    intVars["file_size"] = 0; intVars["file_exists"] = 0;
    intVars["file_written"] = 0; intVars["file_appended"] = 0;
    intVars["file_deleted"] = 0; intVars["file_copied"] = 0;
    intVars["file_moved"] = 0; intVars["file_count"] = 0;
    boolVars["file_exists"] = false; boolVars["file_written"] = false;
    boolVars["file_appended"] = false; boolVars["file_deleted"] = false;
    boolVars["file_copied"] = false; boolVars["file_moved"] = false;

    systemVariables["system_result"] = true;
    systemVariables["return"] = true;
    intVars["system_result"] = 0; intVars["return"] = 0;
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
//                                    VARIABLE ACCESS
// ============================================================================================
string getValueAsString(const string& arg) {
    if (arg.empty()) return "";
    if (arg[0] == '"' && arg[arg.length()-1] == '"') {
        return unescapeString(arg.substr(1, arg.length()-2));
    }
    if (arg[0] == '\'' && arg[arg.length()-1] == '\'') {
        return string(1, arg[1]);
    }
    // Check for array indexing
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
    if (strVars.count(arg)) return strVars[arg];
    if (intVars.count(arg)) return to_string(intVars[arg]);
    if (doubleVars.count(arg)) return to_string(doubleVars[arg]);
    if (boolVars.count(arg)) return boolVars[arg] ? "true" : "false";
    // Check arrays (whole-array display)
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
    if (isNumber(arg)) return arg;
    if (isBoolean(arg)) return arg;
    // Handle string concatenation with +
    {
        size_t plusPos = arg.find('+');
        if (plusPos != string::npos) {
            string left = trim(arg.substr(0, plusPos));
            string right = trim(arg.substr(plusPos + 1));
            bool leftIsStr = (left.length() >= 2 && left[0] == '"' && left[left.length()-1] == '"') || strVars.count(left);
            bool rightIsStr = (right.length() >= 2 && right[0] == '"' && right[right.length()-1] == '"') || strVars.count(right);
            if (leftIsStr || rightIsStr) {
                string lstr = getValueAsString(left);
                string rstr = getValueAsString(right);
                return lstr + rstr;
            }
        }
    }
    return arg;
}

// Forward declaration
bool evaluateCondition(const string& expr);

void setVariable(const string& var, const string& value) {
    string val = trim(value);

    if (systemVariables.count(var)) {
        printWarning("Cannot modify system variable: " + var);
        return;
    }

    if (!val.empty() && isCallExpr(val)) {
        string result = evalCallExpr(val);
        setVariable(var, result);
        return;
    }

    // Check for input function call on the right-hand side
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
        bool isStrArray = false;
        bool isFloatArray = false;

        for (int i = 0; i < (int)items.size(); i++) {
            string item = trim(items[i]);
            if (item[0] == '"' && item[item.length()-1] == '"') {
                isStrArray = true;
            } else if (!isNumber(item)) {
                isStrArray = true;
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
            intArrays.erase(var);
            doubleArrays.erase(var);
        } else if (isFloatArray) {
            doubleArrays[var].clear();
            for (int i = 0; i < (int)items.size(); i++) {
                doubleArrays[var].push_back(parseDouble(trim(items[i])));
            }
            intArrays.erase(var);
            strArrays.erase(var);
        } else {
            intArrays[var].clear();
            for (int i = 0; i < (int)items.size(); i++) {
                intArrays[var].push_back(parseInt(trim(items[i])));
            }
            strArrays.erase(var);
            doubleArrays.erase(var);
        }
        return;
    }

    if (val[0] == '"' && val[val.length()-1] == '"') {
        strVars[var] = unescapeString(val.substr(1, val.length()-2));
        intVars.erase(var);
        doubleVars.erase(var);
        boolVars.erase(var);
        return;
    }

    if (val[0] == '\'' && val[val.length()-1] == '\'') {
        strVars[var] = string(1, val[1]);
        intVars.erase(var);
        doubleVars.erase(var);
        boolVars.erase(var);
        return;
    }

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

    if (isNumber(val)) {
        if (val.find('.') != string::npos || val.find('e') != string::npos) {
            doubleVars[var] = parseDouble(val);
            intVars.erase(var);
            strVars.erase(var);
            boolVars.erase(var);
        } else {
            intVars[var] = parseInt(val);
            doubleVars.erase(var);
            strVars.erase(var);
            boolVars.erase(var);
        }
        return;
    }

    // Array indexing on RHS
    size_t arrPos = val.find('[');
    if (arrPos != string::npos && val[val.length()-1] == ']') {
        string arrName = trim(val.substr(0, arrPos));
        string indexStr = val.substr(arrPos + 1, val.length() - arrPos - 2);
        int index = (int)evaluateExpression(indexStr);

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

    if (intVars.count(val)) {
        intVars[var] = intVars[val];
        doubleVars.erase(var); strVars.erase(var); boolVars.erase(var);
        return;
    }
    if (doubleVars.count(val)) {
        doubleVars[var] = doubleVars[val];
        intVars.erase(var); strVars.erase(var); boolVars.erase(var);
        return;
    }
    if (strVars.count(val)) {
        strVars[var] = strVars[val];
        intVars.erase(var); doubleVars.erase(var); boolVars.erase(var);
        return;
    }
    if (boolVars.count(val)) {
        boolVars[var] = boolVars[val];
        intVars.erase(var); doubleVars.erase(var); strVars.erase(var);
        return;
    }

    strVars[var] = val;
    intVars.erase(var);
    doubleVars.erase(var);
    boolVars.erase(var);
}

// ============================================================================================
//                                    EXPRESSION HELPERS
// ============================================================================================
double evalExprForPrint(string tok) {
    while (true) {
        size_t openPos = tok.find('(');
        if (openPos == string::npos) break;
        int depth = 0;
        size_t closePos = string::npos;
        for (size_t i = openPos; i < tok.length(); i++) {
            if (tok[i] == '(') depth++;
            else if (tok[i] == ')') { depth--; if (depth == 0) { closePos = i; break; } }
        }
        if (closePos == string::npos) break;
        string inner = tok.substr(openPos + 1, closePos - openPos - 1);
        double innerVal = evalExprForPrint(inner);
        string innerStr = (innerVal == (long long)innerVal) ? to_string((long long)innerVal) : to_string(innerVal);
        tok = tok.substr(0, openPos) + innerStr + tok.substr(closePos + 1);
    }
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

bool looksLikeComparisonExpr(const string& tok) {
    if (tok.empty()) return false;
    if (tok[0] == '"' || tok[0] == '\'') return false;
    return tok.find("==") != string::npos || tok.find("!=") != string::npos ||
           tok.find("<=") != string::npos || tok.find(">=") != string::npos ||
           tok.find('<') != string::npos  || tok.find('>') != string::npos;
}

bool looksLikeArithmeticExpr(const string& tok) {
    if (tok.empty()) return false;
    if (tok[0] == '"' || tok[0] == '\'') return false;
    if (isNumber(tok)) return false;
    if (intVars.count(tok) || doubleVars.count(tok) ||
        strVars.count(tok) || boolVars.count(tok)) return false;
    for (size_t i = 0; i < tok.length(); i++) {
        char c = tok[i];
        if (c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^' || c == '(') return true;
    }
    return false;
}

bool isCallExpr(const string& tok) {
    if (tok.length() < 5) return false;
    string head = toLower(tok.substr(0, 4));
    if (head != "call") return false;
    if (tok.length() > 4 && tok[4] != ' ') return false;
    return true;
}

string evalArgToken(const string& tok) {
    string t = trim(tok);
    if (toLower(t).find("call") == string::npos) return t;
    return substituteCallExprs(t);
}

string evalCallExpr(const string& callTok) {
    string rest = trim(callTok.substr(4));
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
        size_t closeParen = i - 1;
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
        if (j == nameStart) { pos = callPos + 4; continue; }
        while (j < result.length() && result[j] == ' ') j++;
        if (j >= result.length() || result[j] != '(') { pos = callPos + 4; continue; }

        int depth = 0;
        size_t k = j;
        for (; k < result.length(); k++) {
            if (result[k] == '(') depth++;
            else if (result[k] == ')') { depth--; if (depth == 0) { k++; break; } }
        }
        size_t callEnd = k;
        string callTok = result.substr(callPos, callEnd - callPos);
        string value = evalCallExpr(callTok);
        result = result.substr(0, callPos) + value + result.substr(callEnd);
        pos = callPos + value.length();
    }
    return result;
}
