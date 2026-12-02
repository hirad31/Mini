#include "interpreter.h"
#include "values.h"
#include "errors.h"
#include "builtins.h"
#include "math_extra.h"
#include "filesystem_ops.h"
#include "graphics.h"
#include "random_extra.h"
#include "compiler.h"
#include "input_events.h"
#include "plugin_manager.h"

// ============================================================================================
//                                    EVALUATE EXPRESSION
// ============================================================================================
double evaluateExpression(string expr) {
    expr = trim(expr);
    if (expr.empty()) return 0;

    if (expr[0] == '(' && expr[expr.length()-1] == ')') {
        return evaluateExpression(expr.substr(1, expr.length()-2));
    }

    // Check for string concatenation
    size_t plusPos = expr.find('+');
    if (plusPos != string::npos) {
        string left = trim(expr.substr(0, plusPos));
        string right = trim(expr.substr(plusPos + 1));
        bool leftIsStr = (left.length() >= 2 && left[0] == '"' && left[left.length()-1] == '"') || strVars.count(left);
        bool rightIsStr = (right.length() >= 2 && right[0] == '"' && right[right.length()-1] == '"') || strVars.count(right);
        if (leftIsStr || rightIsStr) {
            string lstr = getValueAsString(left);
            string rstr = getValueAsString(right);
            strVars["concat"] = lstr + rstr;
            return 0;
        }
    }

    if (isNumber(expr)) return parseDouble(expr);

    if (intVars.count(expr)) return intVars[expr];
    if (doubleVars.count(expr)) return doubleVars[expr];
    if (boolVars.count(expr)) return boolVars[expr] ? 1 : 0;
    if (strVars.count(expr)) return 0;

    // Array access
    size_t arrPos = expr.find('[');
    if (arrPos != string::npos) {
        size_t endPos = expr.find(']', arrPos);
        if (endPos != string::npos) {
            string arrName = expr.substr(0, arrPos);
            string indexStr = expr.substr(arrPos + 1, endPos - arrPos - 1);
            int index = (int)evaluateExpression(indexStr);
            if (intArrays.count(arrName) && index >= 0 && index < (int)intArrays[arrName].size()) return intArrays[arrName][index];
            else if (doubleArrays.count(arrName) && index >= 0 && index < (int)doubleArrays[arrName].size()) return doubleArrays[arrName][index];
            else if (strArrays.count(arrName) && index >= 0 && index < (int)strArrays[arrName].size()) {
                strVars["at"] = strArrays[arrName][index];
                return 0;
            }
        }
    }

    // Replace variables in expression
    string processed = expr;
    for (auto it = strVars.begin(); it != strVars.end(); ++it) {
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
    for (auto it = intVars.begin(); it != intVars.end(); ++it) {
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
    for (auto it = doubleVars.begin(); it != doubleVars.end(); ++it) {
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
    for (auto it = boolVars.begin(); it != boolVars.end(); ++it) {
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

    // Handle exponentiation
    for (int i = 0; i < (int)ops.size(); i++) {
        if (ops[i] == '^') {
            double c = pow(nums[i], nums[i+1]);
            nums[i] = c;
            nums.erase(nums.begin() + i + 1);
            ops.erase(ops.begin() + i);
            i--;
        }
    }

    // Handle multiplication, division, modulo
    for (int i = 0; i < (int)ops.size(); i++) {
        if (ops[i] == '*' || ops[i] == '/' || ops[i] == '%') {
            double c;
            if (ops[i] == '*') c = nums[i] * nums[i+1];
            else if (ops[i] == '/') c = (nums[i+1] != 0 ? nums[i] / nums[i+1] : 0);
            else c = (nums[i+1] != 0 ? fmod(nums[i], nums[i+1]) : 0);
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
//                                    EVALUATE CONDITION
// ============================================================================================
bool evaluateCondition(const string& expr) {
    string e = trim(expr);
    if (e.empty()) return false;

    {
        vector<string> direct = splitWhitespaceArgs(e);
        if (!direct.empty()) {
            string op = toLower(direct[0]);
            if (op == "key_pressed") {
                if (direct.size() >= 2) builtin_key_pressed({direct[1]});
                return boolVars["key_pressed"];
            }
            if (op == "mouse_pressed") {
                if (direct.size() >= 2) builtin_mouse_pressed({direct[1]});
                return boolVars["mouse_pressed"];
            }
            if (op == "mouse_clicked") {
                if (direct.size() >= 2) builtin_mouse_clicked({direct[1]});
                return boolVars["mouse_clicked"];
            }
        }
    }

    if (e[0] == '(' && e[e.length()-1] == ')') {
        return evaluateCondition(e.substr(1, e.length()-2));
    }

    if (startsWith(e, "not ")) return !evaluateCondition(e.substr(4));
    if (startsWith(e, "!")) return !evaluateCondition(e.substr(1));

    // AND (symbol)
    size_t andPos = e.find("&&");
    if (andPos != string::npos) {
        return evaluateCondition(trim(e.substr(0, andPos))) && evaluateCondition(trim(e.substr(andPos + 2)));
    }
    // AND (keyword)
    {
        size_t pos = e.rfind(" and ");
        if (pos != string::npos) {
            return evaluateCondition(trim(e.substr(0, pos))) && evaluateCondition(trim(e.substr(pos + 5)));
        }
    }
    // OR (symbol)
    size_t orPos = e.find("||");
    if (orPos != string::npos) {
        return evaluateCondition(trim(e.substr(0, orPos))) || evaluateCondition(trim(e.substr(orPos + 2)));
    }
    // OR (keyword)
    {
        size_t pos = e.rfind(" or ");
        if (pos != string::npos) {
            return evaluateCondition(trim(e.substr(0, pos))) || evaluateCondition(trim(e.substr(pos + 4)));
        }
    }

    // <=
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

    // >=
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

    // <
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

    // >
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

    // ==
    size_t eqPos = e.find("==");
    if (eqPos != string::npos) {
        string left = trim(e.substr(0, eqPos));
        string right = trim(e.substr(eqPos + 2));
        string lstr = getValueAsString(left);
        string rstr = getValueAsString(right);
        if (isNumber(lstr) && isNumber(rstr)) return abs(parseDouble(lstr) - parseDouble(rstr)) < 0.0001;
        if (looksLikeArithmeticExpr(left) || looksLikeArithmeticExpr(right)) {
            double lval = looksLikeArithmeticExpr(left) ? evalExprForPrint(left) : parseDouble(lstr);
            double rval = looksLikeArithmeticExpr(right) ? evalExprForPrint(right) : parseDouble(rstr);
            return abs(lval - rval) < 0.0001;
        }
        if (isBoolean(lstr) && isBoolean(rstr)) {
            bool lb = (lstr == "true" || lstr == "TRUE" || lstr == "yes");
            bool rb = (rstr == "true" || rstr == "TRUE" || rstr == "yes");
            return lb == rb;
        }
        return lstr == rstr;
    }

    // !=
    size_t nePos = e.find("!=");
    if (nePos != string::npos) {
        string left = trim(e.substr(0, nePos));
        string right = trim(e.substr(nePos + 2));
        string lstr = getValueAsString(left);
        string rstr = getValueAsString(right);
        if (isNumber(lstr) && isNumber(rstr)) return abs(parseDouble(lstr) - parseDouble(rstr)) >= 0.0001;
        if (looksLikeArithmeticExpr(left) || looksLikeArithmeticExpr(right)) {
            double lval = looksLikeArithmeticExpr(left) ? evalExprForPrint(left) : parseDouble(lstr);
            double rval = looksLikeArithmeticExpr(right) ? evalExprForPrint(right) : parseDouble(rstr);
            return abs(lval - rval) >= 0.0001;
        }
        if (isBoolean(lstr) && isBoolean(rstr)) {
            bool lb = (lstr == "true" || lstr == "TRUE" || lstr == "yes");
            bool rb = (rstr == "true" || rstr == "TRUE" || rstr == "yes");
            return lb != rb;
        }
        return lstr != rstr;
    }

    if (e == "true" || e == "TRUE" || e == "yes") return true;
    if (e == "false" || e == "FALSE" || e == "no") return false;
    if (boolVars.count(e)) return boolVars[e];
    if (intVars.count(e)) return intVars[e] != 0;
    if (doubleVars.count(e)) return doubleVars[e] != 0;
    if (isNumber(e)) return parseDouble(e) != 0;
    if (strVars.count(e)) return !strVars[e].empty();
    return false;
}

// ============================================================================================
//                                    FIND MATCHING END
// ============================================================================================
static string getLineCommand(const string& sourceLine) {
    string line = trim(stripComments(sourceLine));
    if (line.empty()) return "";
    size_t end = 0;
    while (end < line.size() && !isspace((unsigned char)line[end]) && line[end] != '(') ++end;
    return toLower(line.substr(0, end));
}

static string getControlCondition(const string& sourceLine, const string& keyword) {
    string line = trim(stripComments(sourceLine));
    if (line.empty()) return "";
    string low = toLower(line);
    if (!startsWith(low, keyword)) return "";

    string rest = trim(line.substr(keyword.size()));
    if (rest.empty()) return "";
    if (rest[0] == '(') {
        int depth = 0;
        bool inString = false;
        bool escaped = false;
        for (size_t i = 0; i < rest.size(); ++i) {
            char ch = rest[i];
            if (inString) {
                if (escaped) { escaped = false; continue; }
                if (ch == '\\') { escaped = true; continue; }
                if (ch == '"') inString = false;
                continue;
            }
            if (ch == '"') { inString = true; continue; }
            if (ch == '(') ++depth;
            else if (ch == ')' && --depth == 0) return trim(rest.substr(1, i - 1));
        }
        return trim(rest.substr(1));
    }
    while (!rest.empty() && (rest.back() == '{' || rest.back() == ';')) rest = trim(rest.substr(0, rest.size() - 1));
    return rest;
}

static string stripOuterConditionParens(string condition) {
    condition = trim(condition);
    if (condition.size() >= 2 && condition.front() == '(' && condition.back() == ')')
        return trim(condition.substr(1, condition.size() - 2));
    return condition;
}

static bool lineHasBrace(const string& sourceLine, char wanted) {
    string line = stripComments(sourceLine);
    bool inString = false;
    bool inChar = false;
    bool escaped = false;
    for (char ch : line) {
        if (inString || inChar) {
            if (escaped) { escaped = false; continue; }
            if (ch == '\\') { escaped = true; continue; }
            if ((inString && ch == '"') || (inChar && ch == '\'')) {
                inString = false;
                inChar = false;
            }
            continue;
        }
        if (ch == '"') { inString = true; continue; }
        if (ch == '\'') { inChar = true; continue; }
        if (ch == wanted) return true;
    }
    return false;
}

static bool nextBlockLineStartsWithElse(int lineIndex) {
    for (int i = lineIndex + 1; i < (int)programLines.size(); ++i) {
        string next = trim(stripComments(programLines[i]));
        if (next.empty()) continue;
        return startsWith(toLower(next), "else");
    }
    return false;
}

static bool isBlockStartCommand(const string& command) {
    return command == "if" || command == "while" || command == "for" ||
           command == "forstep" || command == "foreach" || command == "repeat" ||
           command == "func";
}

static bool blockEndMatches(const string& endCommand, const string& blockCommand) {
    if (endCommand == "end") return true;
    if (endCommand == "endif") return blockCommand == "if";
    if (endCommand == "endwhile") return blockCommand == "while";
    if (endCommand == "endfor") return blockCommand == "for" || blockCommand == "forstep";
    if (endCommand == "endforeach") return blockCommand == "foreach";
    if (endCommand == "endrepeat") return blockCommand == "repeat";
    if (endCommand == "endfunc") return blockCommand == "func";
    return false;
}

int findMatchingEnd(int startLine, const string& startKeyword, const string& endKeyword) {
    struct BlockFrame { string command; bool braceDelimited; };
    vector<BlockFrame> stack;
    stack.push_back({startKeyword, lineHasBrace(programLines[startLine], '{')});

    for (int i = startLine + 1; i < (int)programLines.size(); ++i) {
        const string cleaned = trim(stripComments(programLines[i]));
        if (cleaned.empty()) continue;
        const string command = getLineCommand(cleaned);

        // A brace followed by else/else-if closes only the previous branch body;
        // it does not close the surrounding if statement.
        const bool braceElseTransition = !cleaned.empty() && cleaned[0] == '}' &&
            (toLower(cleaned).find("else") != string::npos ||
             (stack.back().command == "if" && nextBlockLineStartsWithElse(i)));
        if (!cleaned.empty() && cleaned[0] == '}' && !braceElseTransition) {
            if (!stack.empty() && stack.back().braceDelimited) {
                stack.pop_back();
                if (stack.empty()) return i;
            }
            continue;
        }

        if (isBlockStartCommand(command)) {
            stack.push_back({command, lineHasBrace(cleaned, '{')});
            continue;
        }

        if (!stack.empty() && !stack.back().braceDelimited && blockEndMatches(command, stack.back().command)) {
            stack.pop_back();
            if (stack.empty()) return i;
        }
    }
    (void)endKeyword;
    return -1;
}

// ============================================================================================
//                                    EXECUTE LINE
// ============================================================================================
void executeBlock(int start, int end);
void executeLine(const string& line) {
    updateInputEvents();
    string l = stripComments(line);
    if (l.empty() || l[0] == ';') return;

    if (traceMode) {
        cout << colorize("[TRACE] ", COLOR_MAGENTA) << l << endl;
    }

    stringstream ss(l);
    string ignoredFirstToken;
    ss >> ignoredFirstToken; // Keep stream-based argument parsing for legacy commands.

    // Parse the command name independently from the first whitespace token. This
    // keeps spaces inside calls such as println("hello world") intact.
    size_t commandEnd = 0;
    while (commandEnd < l.size() && !isspace((unsigned char)l[commandEnd]) && l[commandEnd] != '(')
        ++commandEnd;
    string cmd = l.substr(0, commandEnd);
    string afterCmd;
    if (commandEnd < l.size() && l[commandEnd] == '(') {
        int parenDepth = 0;
        bool inString = false;
        bool inChar = false;
        bool escaped = false;
        size_t closePos = string::npos;
        for (size_t i = commandEnd; i < l.size(); ++i) {
            char ch = l[i];
            if (inString || inChar) {
                if (escaped) { escaped = false; continue; }
                if (ch == '\\') { escaped = true; continue; }
                if ((inString && ch == '"') || (inChar && ch == '\'')) { inString = false; inChar = false; }
                continue;
            }
            if (ch == '"') { inString = true; continue; }
            if (ch == '\'') { inChar = true; continue; }
            if (ch == '(') ++parenDepth;
            else if (ch == ')') {
                --parenDepth;
                if (parenDepth == 0) { closePos = i; break; }
            }
        }
        if (closePos != string::npos) {
            afterCmd = l.substr(commandEnd + 1, closePos - commandEnd - 1);
            string trailing = trim(l.substr(closePos + 1));
            if (!trailing.empty()) afterCmd += " " + trailing;
        } else {
            afterCmd = trim(l.substr(commandEnd + 1));
        }
    } else {
        afterCmd = trim(l.substr(commandEnd));
    }
    if (commandEnd < l.size() && l[commandEnd] == '(') {
        ss.clear();
        ss.str(afterCmd);
    }
    string lowerCmd = toLower(cmd);
    vector<string> commandArgs = splitWhitespaceArgs(afterCmd);

    // ============ PRINT FUNCTIONS ============
    if (lowerCmd == "print") {
        string arg = afterCmd; arg = trim(arg);
        vector<string> args;
        if (isCallExpr(arg)) args.push_back(evalCallExpr(arg));
        else args = splitPrintArgs(arg);
        builtin_print(args);
    }
    else if (lowerCmd == "println") {
        string arg = afterCmd; arg = trim(arg);
        vector<string> args;
        if (isCallExpr(arg)) args.push_back(evalCallExpr(arg));
        else args = splitPrintArgs(arg);
        builtin_println(args);
    }
    else if (lowerCmd == "print_nl") {
        string arg = afterCmd; arg = trim(arg);
        vector<string> args;
        if (isCallExpr(arg)) args.push_back(evalCallExpr(arg));
        else args = splitPrintArgs(arg);
        builtin_print_nl(args);
    }
    else if (lowerCmd == "print_hex") { string arg; ss >> arg; builtin_print_hex({arg}); }
    else if (lowerCmd == "print_bin") { string arg; ss >> arg; builtin_print_bin({arg}); }
    else if (lowerCmd == "print_oct") { string arg; ss >> arg; builtin_print_oct({arg}); }
    else if (lowerCmd == "print_float") { string arg; ss >> arg; builtin_print_float({arg}); }
    else if (lowerCmd == "print_table") { string cols, width; ss >> cols >> width; vector<string> args; args.push_back(cols); if (!width.empty()) args.push_back(width); builtin_print_table(args); }

    // ============ INPUT FUNCTIONS ============
    else if (lowerCmd == "input") { string arg = afterCmd; arg = trim(arg); vector<string> args; if (!arg.empty()) args.push_back(arg); builtin_input(args); }
    else if (lowerCmd == "input_int") { string arg = afterCmd; arg = trim(arg); vector<string> args; if (!arg.empty()) args.push_back(arg); builtin_input_int(args); }
    else if (lowerCmd == "input_str") { string arg = afterCmd; arg = trim(arg); vector<string> args; if (!arg.empty()) args.push_back(arg); builtin_input_str(args); }
    else if (lowerCmd == "input_char") { string arg = afterCmd; arg = trim(arg); vector<string> args; if (!arg.empty()) args.push_back(arg); builtin_input_char(args); }
    else if (lowerCmd == "input_bool") { string arg = afterCmd; arg = trim(arg); vector<string> args; if (!arg.empty()) args.push_back(arg); builtin_input_bool(args); }

    // ============ SYSTEM FUNCTIONS ============
    else if (lowerCmd == "clear" || lowerCmd == "cls") { builtin_clear({}); }
    else if (lowerCmd == "rand") { string arg; ss >> arg; vector<string> args; if (!arg.empty()) args.push_back(arg); builtin_rand(args); }
    else if (lowerCmd == "randrange") { string minVal, maxVal; ss >> minVal >> maxVal; builtin_randrange({minVal, maxVal}); }
    else if (lowerCmd == "rand_float") { string minVal, maxVal; ss >> minVal >> maxVal; builtin_rand_float({minVal, maxVal}); }
    else if (lowerCmd == "rand_str") { string len; ss >> len; builtin_rand_str({len}); }
    else if (lowerCmd == "rand_choice") { string list; ss >> list; builtin_rand_choice({list}); }
    else if (lowerCmd == "sleep") { string arg = trim(afterCmd); if (!arg.empty()) builtin_sleep({arg}); }
    else if (lowerCmd == "sleep_sec") { string arg = trim(afterCmd); if (!arg.empty()) builtin_sleep_sec({arg}); }
    else if (lowerCmd == "wait") { builtin_wait(commandArgs); }
    else if (lowerCmd == "add") {
        string pluginName = trim(afterCmd);
        const string marker = ":;:";
        size_t first = pluginName.find(marker);
        if (first != string::npos) {
            size_t second = pluginName.find(marker, first + marker.size());
            if (second != string::npos) pluginName = trim(pluginName.substr(first + marker.size(), second - first - marker.size()));
        }
        if (!pluginName.empty() && pluginName.front() == '"' && pluginName.back() == '"')
            pluginName = pluginName.substr(1, pluginName.size() - 2);
        loadMiniPlugin(pluginName);
    }
    else if (lowerCmd == "stop") { builtin_stop({}); }
    else if (lowerCmd == "gotoxy") { string x, y; ss >> x >> y; builtin_gotoxy({x, y}); }
    else if (lowerCmd == "color") { string c; ss >> c; builtin_color({c}); }
    else if (lowerCmd == "key") { builtin_key({}); }
    else if (lowerCmd == "key_wait") { builtin_key_wait({}); }
    else if (lowerCmd == "beep") { string freq, dur; ss >> freq >> dur; vector<string> args; if (!freq.empty()) args.push_back(freq); if (!dur.empty()) args.push_back(dur); builtin_beep(args); }
    else if (lowerCmd == "exit" || lowerCmd == "quit") { builtin_exit({}); }
    else if (lowerCmd == "help") { builtin_help({}); }
    else if (lowerCmd == "pause") { cout << "Press any key to continue..." << endl; getch_block(); }
    else if (lowerCmd == "version") { cout << colorize(MINI_VERSION_FULL, COLOR_BRIGHT_CYAN) << endl; cout << "Author: " << MINI_AUTHOR << endl; cout << "Copyright: " << MINI_COPYRIGHT << endl; }

    // ============ ARRAY FUNCTIONS ============
    else if (lowerCmd == "push" || lowerCmd == "pop") {
        string rest; getline(ss, rest);
        vector<string> parts;
        if (rest.find(',') != string::npos) { parts = splitArgsTopLevel(rest); for (auto& p : parts) p = trim(p); }
        else { stringstream rs(rest); string tok; while (rs >> tok) parts.push_back(tok); }
        if (parts.empty()) { printError(string(lowerCmd == "push" ? "push" : "pop") + " requires an array name"); }
        else {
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
    else if (lowerCmd == "array_push") { string arrName, val; ss >> arrName >> val; builtin_array_push({arrName, val}); }
    else if (lowerCmd == "array_push_str") { string arrName, val; ss >> arrName >> val; builtin_array_push_str({arrName, val}); }
    else if (lowerCmd == "array_push_float") { string arrName, val; ss >> arrName >> val; builtin_array_push_float({arrName, val}); }
    else if (lowerCmd == "array_pop") { string arrName; ss >> arrName; builtin_array_pop({arrName}); }
    else if (lowerCmd == "array_pop_str") { string arrName; ss >> arrName; builtin_array_pop_str({arrName}); }
    else if (lowerCmd == "array_pop_float") { string arrName; ss >> arrName; builtin_array_pop_float({arrName}); }
    else if (lowerCmd == "array_size") { string arrName; ss >> arrName; builtin_array_size({arrName}); }
    else if (lowerCmd == "array_sort") { string arrName; ss >> arrName; builtin_array_sort({arrName}); }
    else if (lowerCmd == "array_reverse") { string arrName; ss >> arrName; builtin_array_reverse({arrName}); }
    else if (lowerCmd == "array_contains") { string arrName, val; ss >> arrName >> val; builtin_array_contains({arrName, val}); }
    else if (lowerCmd == "array_clear") { string arrName; ss >> arrName; builtin_array_clear({arrName}); }
    else if (lowerCmd == "array_at") { string arrName, idx; ss >> arrName >> idx; builtin_array_at({arrName, idx}); }
    else if (lowerCmd == "array_index_of") { string arrName, val; ss >> arrName >> val; builtin_array_index_of({arrName, val}); }

    // ============ DICTIONARY FUNCTIONS ============
    else if (lowerCmd == "dict_set") { string dictName, key, value; ss >> dictName >> key; value = afterCmd; value = trim(value); builtin_dict_set({dictName, key, value}); }
    else if (lowerCmd == "dict_get") { string dictName, key; ss >> dictName >> key; builtin_dict_get({dictName, key}); }
    else if (lowerCmd == "dict_remove") { string dictName, key; ss >> dictName >> key; builtin_dict_remove({dictName, key}); }
    else if (lowerCmd == "dict_contains") { string dictName, key; ss >> dictName >> key; builtin_dict_contains({dictName, key}); }
    else if (lowerCmd == "dict_keys") { string dictName; ss >> dictName; builtin_dict_keys({dictName}); }
    else if (lowerCmd == "dict_size") { string dictName; ss >> dictName; builtin_dict_size({dictName}); }
    else if (lowerCmd == "dict_clear") { string dictName; ss >> dictName; builtin_dict_clear({dictName}); }

    // ============ STRING FUNCTIONS ============
    else if (lowerCmd == "str_len") { string var; ss >> var; builtin_str_len({var}); }
    else if (lowerCmd == "str_substr") { string var, start, len; ss >> var >> start >> len; builtin_str_substr({var, start, len}); }
    else if (lowerCmd == "str_replace") { string var, from, to; ss >> var >> from >> to; builtin_str_replace({var, from, to}); }
    else if (lowerCmd == "str_contains") { string var, sub; ss >> var >> sub; builtin_str_contains({var, sub}); }
    else if (lowerCmd == "str_find") { string var, sub; ss >> var >> sub; builtin_str_find({var, sub}); }
    else if (lowerCmd == "str_starts_with") { string var, prefix; ss >> var >> prefix; builtin_str_starts_with({var, prefix}); }
    else if (lowerCmd == "str_ends_with") { string var, suffix; ss >> var >> suffix; builtin_str_ends_with({var, suffix}); }
    else if (lowerCmd == "str_trim") { string var = afterCmd; var = trim(var); builtin_str_trim({var}); }
    else if (lowerCmd == "str_upper") { string var; ss >> var; builtin_str_upper({var}); }
    else if (lowerCmd == "str_lower") { string var; ss >> var; builtin_str_lower({var}); }
    else if (lowerCmd == "str_capitalize") { string var; ss >> var; builtin_str_capitalize({var}); }
    else if (lowerCmd == "str_repeat") { string var, n; ss >> var >> n; builtin_str_repeat({var, n}); }
    else if (lowerCmd == "str_split") { string var, delim; ss >> var >> delim; builtin_str_split({var, delim}); }
    else if (lowerCmd == "str_join") { string arrName, delim; ss >> arrName >> delim; builtin_str_join({arrName, delim}); }
    else if (lowerCmd == "str_reverse") { string var; ss >> var; builtin_str_reverse({var}); }
    else if (lowerCmd == "str_count") { string var, sub; ss >> var >> sub; builtin_str_count({var, sub}); }
    else if (lowerCmd == "str_index_of") { string var, sub; ss >> var >> sub; builtin_str_index_of({var, sub}); }
    else if (lowerCmd == "len") { string var; ss >> var; builtin_len({var}); }

    // ============ MATH FUNCTIONS ============
    else if (lowerCmd == "sin") { string x; ss >> x; builtin_math_sin({x}); }
    else if (lowerCmd == "cos") { string x; ss >> x; builtin_math_cos({x}); }
    else if (lowerCmd == "tan") { string x; ss >> x; builtin_math_tan({x}); }
    else if (lowerCmd == "sin_deg") { string x; ss >> x; builtin_math_sin_deg({x}); }
    else if (lowerCmd == "cos_deg") { string x; ss >> x; builtin_math_cos_deg({x}); }
    else if (lowerCmd == "tan_deg") { string x; ss >> x; builtin_math_tan_deg({x}); }
    else if (lowerCmd == "sqrt") { string x; ss >> x; builtin_math_sqrt({x}); }
    else if (lowerCmd == "pow") { string x, y; ss >> x >> y; builtin_math_pow({x, y}); }
    else if (lowerCmd == "abs") { string x; ss >> x; builtin_math_abs({x}); }
    else if (lowerCmd == "min") { string a, b; ss >> a >> b; builtin_math_min({a, b}); }
    else if (lowerCmd == "max") { string a, b; ss >> a >> b; builtin_math_max({a, b}); }
    else if (lowerCmd == "clamp") { string x, mn, mx; ss >> x >> mn >> mx; builtin_math_clamp({x, mn, mx}); }
    else if (lowerCmd == "gcd") { string a, b; ss >> a >> b; builtin_math_gcd({a, b}); }
    else if (lowerCmd == "lcm") { string a, b; ss >> a >> b; builtin_math_lcm({a, b}); }
    else if (lowerCmd == "factorial") { string n; ss >> n; builtin_math_factorial({n}); }
    else if (lowerCmd == "fibonacci") { string n; ss >> n; builtin_math_fibonacci({n}); }
    else if (lowerCmd == "is_prime") { string n; ss >> n; builtin_math_is_prime({n}); }
    else if (lowerCmd == "lerp") { string a, b, t; ss >> a >> b >> t; builtin_math_lerp({a, b, t}); }
    else if (lowerCmd == "floor") { string x; ss >> x; builtin_math_floor({x}); }
    else if (lowerCmd == "ceil") { string x; ss >> x; builtin_math_ceil({x}); }
    else if (lowerCmd == "round") { string x; ss >> x; builtin_math_round({x}); }
    else if (lowerCmd == "log") { string x; ss >> x; string base; ss >> base; vector<string> args = {x}; if (!base.empty()) args.push_back(base); builtin_math_log(args); }
    else if (lowerCmd == "log2") { string x; ss >> x; builtin_math_log2({x}); }
    else if (lowerCmd == "log10") { string x; ss >> x; builtin_math_log10({x}); }
    else if (lowerCmd == "sign") { string x; ss >> x; builtin_math_sign({x}); }

    // ============ FILE FUNCTIONS ============
    else if (lowerCmd == "file_read") { if (!commandArgs.empty()) builtin_file_read({commandArgs[0]}); }
    else if (lowerCmd == "file_write") { builtin_file_write(commandArgs); }
    else if (lowerCmd == "file_append") { builtin_file_append(commandArgs); }
    else if (lowerCmd == "file_exists") { if (!commandArgs.empty()) builtin_file_exists({commandArgs[0]}); }
    else if (lowerCmd == "file_size") { if (!commandArgs.empty()) builtin_file_size({commandArgs[0]}); }
    else if (lowerCmd == "file_delete") { if (!commandArgs.empty()) builtin_file_delete({commandArgs[0]}); }
    else if (lowerCmd == "file_copy") { if (commandArgs.size() >= 2) builtin_file_copy({commandArgs[0], commandArgs[1]}); }
    else if (lowerCmd == "file_move") { if (commandArgs.size() >= 2) builtin_file_move({commandArgs[0], commandArgs[1]}); }
    else if (lowerCmd == "file_list") { if (!commandArgs.empty()) builtin_file_list({commandArgs[0]}); }

    // ============ EASY SYSTEM / INPUT FUNCTIONS ============
    else if (lowerCmd == "cd") { builtin_cd(afterCmd.empty() ? commandArgs : vector<string>{afterCmd}); }
    else if (lowerCmd == "pwd") { builtin_pwd({}); }
    else if (lowerCmd == "edit") { builtin_edit(commandArgs); }
    else if (lowerCmd == "key_pressed") { builtin_key_pressed(commandArgs); }
    else if (lowerCmd == "mouse_pressed") { builtin_mouse_pressed(commandArgs); }
    else if (lowerCmd == "mouse_clicked") { builtin_mouse_clicked(commandArgs); }
    else if (lowerCmd == "mouse_position") { builtin_mouse_position({}); }

    // ============ SYSTEM FUNCTIONS ============
    else if (lowerCmd == "system") { string cmd = afterCmd; cmd = trim(cmd); builtin_system({cmd}); }
    else if (lowerCmd == "debug") { string mode; ss >> mode; builtin_debug({mode}); }
    else if (lowerCmd == "trace") { string mode; ss >> mode; builtin_trace({mode}); }
    else if (lowerCmd == "quiet") { string mode; ss >> mode; builtin_quiet({mode}); }
    else if (lowerCmd == "warnings") { string mode; ss >> mode; builtin_warnings({mode}); }
    else if (lowerCmd == "color_output") { string mode; ss >> mode; builtin_color_output({mode}); }
    else if (lowerCmd == "time") { builtin_time({}); }
    else if (lowerCmd == "clock") { builtin_clock({}); }

    // ============ HASH FUNCTIONS (v4.0.0) ============
    else if (lowerCmd == "md5") { string val = afterCmd; builtin_md5({trim(val)}); }
    else if (lowerCmd == "sha1") { string val = afterCmd; builtin_sha1({trim(val)}); }
    else if (lowerCmd == "hash") { string val = afterCmd; builtin_hash({trim(val)}); }

    // ============ COLLECTION HIGHER-ORDER (v4.0.0) ============
    else if (lowerCmd == "map") { string arrName, funcName; ss >> arrName >> funcName; builtin_map_func({arrName, funcName}); }
    else if (lowerCmd == "filter") { string arrName, funcName; ss >> arrName >> funcName; builtin_filter_func({arrName, funcName}); }
    else if (lowerCmd == "reduce") { string arrName, funcName, init; ss >> arrName >> funcName >> init; builtin_reduce_func({arrName, funcName, init}); }
    else if (lowerCmd == "foreach_call") { string arrName, funcName; ss >> arrName >> funcName; builtin_for_each({arrName, funcName}); }
    else if (lowerCmd == "find") { string arrName, funcName; ss >> arrName >> funcName; builtin_find_func({arrName, funcName}); }
    else if (lowerCmd == "assert") { string cond = afterCmd; cond = trim(cond); size_t commaPos = cond.find(','); vector<string> args; if (commaPos != string::npos) { args.push_back(trim(cond.substr(0, commaPos))); args.push_back(trim(cond.substr(commaPos + 1))); } else { args.push_back(cond); } builtin_assert_func(args); }

    // ============ LET / CONST / DECLARE VARIABLE ============
    else if (lowerCmd == "let") {
        string var, eq, expr; ss >> var >> eq; getline(ss, expr); expr = trim(expr);
        if (isValidIdentifier(var)) setVariable(var, expr);
    }
    else if (lowerCmd == "const") {
        string var, eq, expr; ss >> var >> eq; getline(ss, expr); expr = trim(expr);
        if (isValidIdentifier(var)) { setVariable(var, expr); constMap[var] = 1; }
    }
    else if (lowerCmd == "inc") { string var; ss >> var; if (intVars.count(var)) intVars[var]++; else if (doubleVars.count(var)) doubleVars[var]++; }
    else if (lowerCmd == "dec") { string var; ss >> var; if (intVars.count(var)) intVars[var]--; else if (doubleVars.count(var)) doubleVars[var]--; }
    else if (lowerCmd == "delete") {
        string var; ss >> var;
        intVars.erase(var); strVars.erase(var); doubleVars.erase(var); boolVars.erase(var);
        intArrays.erase(var); strArrays.erase(var); doubleArrays.erase(var); constMap.erase(var);
    }
    else if (lowerCmd == "type" || lowerCmd == "typeof") {
        string var; ss >> var;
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

    // ============ SET VARIABLE ============
    else if (lowerCmd == "set") { string var, eq, expr; ss >> var >> eq; expr = afterCmd; setVariable(var, trim(expr)); }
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

    // ============ SHORTHAND ASSIGNMENTS ============
    else if (l.find("+=") != string::npos) {
        size_t pos = l.find("+=");
        string var = trim(l.substr(0, pos));
        string expr = trim(l.substr(pos + 2));
        if (intVars.count(var)) { intVars[var] += (int)evaluateExpression(expr); doubleVars[var] = intVars[var]; }
        else if (doubleVars.count(var)) { doubleVars[var] += evaluateExpression(expr); intVars[var] = (int)doubleVars[var]; }
        else if (strVars.count(var)) { strVars[var] += getValueAsString(expr); }
    }
    else if (l.find("-=") != string::npos) {
        size_t pos = l.find("-=");
        string var = trim(l.substr(0, pos));
        string expr = trim(l.substr(pos + 2));
        if (intVars.count(var)) { intVars[var] -= (int)evaluateExpression(expr); doubleVars[var] = intVars[var]; }
        else if (doubleVars.count(var)) { doubleVars[var] -= evaluateExpression(expr); intVars[var] = (int)doubleVars[var]; }
    }
    else if (l.find("*=") != string::npos) {
        size_t pos = l.find("*=");
        string var = trim(l.substr(0, pos));
        string expr = trim(l.substr(pos + 2));
        if (intVars.count(var)) { intVars[var] *= (int)evaluateExpression(expr); doubleVars[var] = intVars[var]; }
        else if (doubleVars.count(var)) { doubleVars[var] *= evaluateExpression(expr); intVars[var] = (int)doubleVars[var]; }
    }
    else if (l.find("/=") != string::npos) {
        size_t pos = l.find("/=");
        string var = trim(l.substr(0, pos));
        string expr = trim(l.substr(pos + 2));
        double val = evaluateExpression(expr);
        if (val != 0) {
            if (intVars.count(var)) { intVars[var] /= (int)val; doubleVars[var] = intVars[var]; }
            else if (doubleVars.count(var)) { doubleVars[var] /= val; intVars[var] = (int)doubleVars[var]; }
        }
    }
    else if (l.find("%=") != string::npos) {
        size_t pos = l.find("%=");
        string var = trim(l.substr(0, pos));
        string expr = trim(l.substr(pos + 2));
        double val = evaluateExpression(expr);
        if (val != 0) {
            if (intVars.count(var)) { intVars[var] = intVars[var] % (int)val; doubleVars[var] = intVars[var]; }
            else if (doubleVars.count(var)) { doubleVars[var] = fmod(doubleVars[var], val); intVars[var] = (int)doubleVars[var]; }
        }
    }
    else if (l.length() >= 2 && l.substr(l.length() - 2) == "++") {
        string var = trim(l.substr(0, l.length() - 2));
        if (intVars.count(var)) { intVars[var]++; doubleVars[var] = intVars[var]; }
        else if (doubleVars.count(var)) { doubleVars[var]++; intVars[var] = (int)doubleVars[var]; }
    }
    else if (l.length() >= 2 && l.substr(l.length() - 2) == "--") {
        string var = trim(l.substr(0, l.length() - 2));
        if (intVars.count(var)) { intVars[var]--; doubleVars[var] = intVars[var]; }
        else if (doubleVars.count(var)) { doubleVars[var]--; intVars[var] = (int)doubleVars[var]; }
    }

    // ============ ARRAY INDEX ASSIGNMENT ============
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
            if (intArrays.count(arrName) && index >= 0 && index < (int)intArrays[arrName].size()) intArrays[arrName][index] = (int)evaluateExpression(expr);
            else if (strArrays.count(arrName) && index >= 0 && index < (int)strArrays[arrName].size()) strArrays[arrName][index] = getValueAsString(expr);
            else if (doubleArrays.count(arrName) && index >= 0 && index < (int)doubleArrays[arrName].size()) doubleArrays[arrName][index] = evaluateExpression(expr);
            else printWarning("Array index out of bounds: " + arrName + "[" + to_string(index) + "]");
        }
    }

    // ============ IF STATEMENT ============
    else if (lowerCmd == "if") {
        string condition = stripOuterConditionParens(getControlCondition(l, "if"));
        int ifLine = lineIndex;
        int endLine = findMatchingEnd(ifLine, "if", "endif");
        if (endLine == -1) { printError("Missing matching 'endif' for 'if' statement"); lineIndex = (int)programLines.size(); return; }

        vector<int> markerLines;
        vector<string> conditions;
        vector<bool> isElseBranch;
        markerLines.push_back(ifLine);
        conditions.push_back(condition);
        isElseBranch.push_back(false);

        int depth = 0;
        vector<bool> nestedIfUsesBrace;
        for (int i = ifLine + 1; i < endLine; i++) {
            string nl = trim(stripComments(programLines[i]));
            if (nl.empty()) continue;
            string lowerLine = toLower(nl);
            string command = getLineCommand(nl);
            string branchLine = nl;
            if (startsWith(toLower(nl), "else if")) {
                command = "elif";
                branchLine = "elif" + nl.substr(7);
            } else if (startsWith(toLower(nl), "else")) {
                command = "else";
            }
            if (!nl.empty() && nl[0] == '}') {
                string afterBrace = trim(nl.substr(1));
                if (startsWith(toLower(afterBrace), "else if")) {
                    command = "elif";
                    branchLine = "elif" + afterBrace.substr(7);
                } else if (startsWith(toLower(afterBrace), "else")) {
                    command = "else";
                }
            }
            const bool separateElseTransition = nl == "}" && nextBlockLineStartsWithElse(i);

            if (command == "if") {
                depth++;
                nestedIfUsesBrace.push_back(lineHasBrace(nl, '{'));
            } else if (command == "endif" || command == "end") {
                if (depth > 0) {
                    depth--;
                    if (!nestedIfUsesBrace.empty()) nestedIfUsesBrace.pop_back();
                }
            } else if (!nl.empty() && nl[0] == '}' && command != "else" && command != "elif" && !separateElseTransition) {
                if (depth > 0 && !nestedIfUsesBrace.empty() && nestedIfUsesBrace.back()) {
                    depth--;
                    nestedIfUsesBrace.pop_back();
                }
            }

            if (depth == 0 && command == "elif") {
                markerLines.push_back(i);
                conditions.push_back(stripOuterConditionParens(getControlCondition(branchLine, "elif")));
                isElseBranch.push_back(false);
            } else if (depth == 0 && command == "else") {
                markerLines.push_back(i); conditions.push_back(""); isElseBranch.push_back(true);
            }
        }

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

    // ============ WHILE LOOP ============
    else if (lowerCmd == "while") {
        string condition = stripOuterConditionParens(getControlCondition(l, "while"));
        int startLine = lineIndex;
        int endLine = findMatchingEnd(lineIndex, "while", "endwhile");
        if (endLine == -1) { printError("Missing matching 'endwhile' for 'while' statement"); lineIndex = (int)programLines.size(); return; }
        int iterations = 0;
        g_loopDepth++;
        while (!g_stopFlag && evaluateCondition(condition) && iterations < MAX_LOOP_ITERATIONS) {
            iterations++;
            executeBlock(startLine + 1, endLine);
            bool didBreak = g_breakFlag;
            g_breakFlag = false;
            g_continueFlag = false;
            if (didBreak || g_returnFlag) break;
        }
        g_loopDepth--;
        if (iterations >= MAX_LOOP_ITERATIONS) printWarning("While loop exceeded maximum iterations");
        lineIndex = endLine;
    }

    // ============ FOR LOOP ============
    else if (lowerCmd == "for") {
        string var, eq, startStr, to, endStr;
        ss >> var >> eq >> startStr >> to >> endStr;
        double start = evaluateExpression(startStr);
        double end = evaluateExpression(endStr);
        int startLine = lineIndex;
        int endLine = findMatchingEnd(lineIndex, "for", "endfor");
        if (endLine == -1) { printError("Missing matching 'endfor' for 'for' statement"); lineIndex = (int)programLines.size(); return; }
        int step = (start <= end) ? 1 : -1;
        int iterations = 0;
        g_loopDepth++;
        for (double i = start; !g_stopFlag && ((step > 0) ? (i <= end) : (i >= end)); i += step) {
            iterations++;
            if (iterations > MAX_LOOP_ITERATIONS) break;
            intVars[var] = (int)i; doubleVars[var] = i;
            executeBlock(startLine + 1, endLine);
            bool didBreak = g_breakFlag;
            g_breakFlag = false; g_continueFlag = false;
            if (didBreak || g_returnFlag) break;
        }
        g_loopDepth--;
        if (iterations > MAX_LOOP_ITERATIONS) printWarning("For loop exceeded maximum iterations");
        lineIndex = endLine;
    }

    // ============ FOR STEP LOOP ============
    else if (lowerCmd == "forstep") {
        string var, eq, startStr, to, endStr, stepStr;
        ss >> var >> eq >> startStr >> to >> endStr >> stepStr;
        double start = evaluateExpression(startStr);
        double end = evaluateExpression(endStr);
        double step = evaluateExpression(stepStr);
        int startLine = lineIndex;
        int endLine = findMatchingEnd(lineIndex, "forstep", "endfor");
        if (endLine == -1) { printError("Missing matching 'endfor' for 'forstep' statement"); lineIndex = (int)programLines.size(); return; }
        if (step == 0) step = 1;
        int iterations = 0;
        g_loopDepth++;
        for (double i = start; !g_stopFlag && ((step > 0) ? (i <= end) : (i >= end)); i += step) {
            iterations++;
            if (iterations > MAX_LOOP_ITERATIONS) break;
            intVars[var] = (int)i; doubleVars[var] = i;
            executeBlock(startLine + 1, endLine);
            bool didBreak = g_breakFlag;
            g_breakFlag = false; g_continueFlag = false;
            if (didBreak || g_returnFlag) break;
        }
        g_loopDepth--;
        if (iterations > MAX_LOOP_ITERATIONS) printWarning("Forstep loop exceeded maximum iterations");
        lineIndex = endLine;
    }

    // ============ FOREACH LOOP ============
    else if (lowerCmd == "foreach") {
        string var, inKeyword, collection;
        ss >> var >> inKeyword >> collection;
        if (toLower(inKeyword) != "in") { printError("foreach syntax: foreach var in collection"); lineIndex = (int)programLines.size(); return; }
        int startLine = lineIndex;
        int endLine = findMatchingEnd(lineIndex, "foreach", "endforeach");
        if (endLine == -1) { printError("Missing matching 'endforeach' for 'foreach' statement"); lineIndex = (int)programLines.size(); return; }
        vector<string> items;
        if (intArrays.count(collection)) { for (int i = 0; i < (int)intArrays[collection].size(); i++) items.push_back(to_string(intArrays[collection][i])); }
        else if (doubleArrays.count(collection)) { for (int i = 0; i < (int)doubleArrays[collection].size(); i++) items.push_back(to_string(doubleArrays[collection][i])); }
        else if (strArrays.count(collection)) { items = strArrays[collection]; }
        else { printError("Unknown collection for foreach: " + collection); lineIndex = (int)programLines.size(); return; }
        int iterations = 0;
        g_loopDepth++;
        for (int i = 0; !g_stopFlag && i < (int)items.size(); i++) {
            iterations++;
            if (iterations > MAX_LOOP_ITERATIONS) break;
            setVariable(var, items[i]);
            executeBlock(startLine + 1, endLine);
            bool didBreak = g_breakFlag;
            g_breakFlag = false; g_continueFlag = false;
            if (didBreak || g_returnFlag) break;
        }
        g_loopDepth--;
        if (iterations > MAX_LOOP_ITERATIONS) printWarning("Foreach loop exceeded maximum iterations");
        lineIndex = endLine;
    }

    // ============ REPEAT LOOP ============
    else if (lowerCmd == "repeat") {
        string nStr, times; ss >> nStr >> times;
        int n = (int)evaluateExpression(nStr);
        int startLine = lineIndex;
        int endLine = findMatchingEnd(lineIndex, "repeat", "endrepeat");
        if (endLine == -1) { printError("Missing matching 'endrepeat' for 'repeat' statement"); lineIndex = (int)programLines.size(); return; }
        int iterations = 0;
        g_loopDepth++;
        for (int i = 0; !g_stopFlag && i < n; i++) {
            iterations++;
            if (iterations > MAX_LOOP_ITERATIONS) break;
            executeBlock(startLine + 1, endLine);
            bool didBreak = g_breakFlag;
            g_breakFlag = false; g_continueFlag = false;
            if (didBreak || g_returnFlag) break;
        }
        g_loopDepth--;
        if (iterations > MAX_LOOP_ITERATIONS) printWarning("Repeat loop exceeded maximum iterations");
        lineIndex = endLine;
    }

    // ============ BREAK / CONTINUE ============
    else if (lowerCmd == "break") { if (g_loopDepth <= 0) printWarning("Break not inside a loop"); else g_breakFlag = true; }
    else if (lowerCmd == "continue") { if (g_loopDepth <= 0) printWarning("Continue not inside a loop"); else g_continueFlag = true; }

    // ============ FUNCTION DEFINITION ============
    else if (lowerCmd == "func") {
        string funcName; ss >> funcName;
        // Handle func name(params) syntax - use afterCmd for full declaration
        // afterCmd contains everything after "func " (e.g. "add(a, b)")
        string fullFuncDecl = afterCmd;
        size_t openParen = fullFuncDecl.find('(');
        if (openParen != string::npos) {
            size_t closeParen = fullFuncDecl.find(')', openParen);
            if (closeParen != string::npos) {
                string paramsStr = fullFuncDecl.substr(openParen + 1, closeParen - openParen - 1);
                funcName = trim(fullFuncDecl.substr(0, openParen));
                vector<string> paramNames;
                if (!paramsStr.empty()) {
                    paramNames = splitString(paramsStr, ",");
                    for (int i = 0; i < (int)paramNames.size(); i++) paramNames[i] = trim(paramNames[i]);
                }
                int startLine = lineIndex;
                int endLine = findMatchingEnd(lineIndex, "func", "endfunc");
                functions[funcName] = [startLine, endLine, paramNames](vector<string> params) -> string {
                    IntVarMap oldInts = intVars; StrVarMap oldStrs = strVars;
                    DoubleVarMap oldDoubles = doubleVars; BoolVarMap oldBools = boolVars;
                    IntArrayMap oldIntArrays = intArrays; StrArrayMap oldStrArrays = strArrays;
                    DoubleArrayMap oldDoubleArrays = doubleArrays;
                    for (int i = 0; i < (int)paramNames.size() && i < (int)params.size(); i++) setVariable(paramNames[i], params[i]);
                    int savedLine = lineIndex;
                    bool savedReturnFlag = g_returnFlag;
                    string savedReturnValue = g_returnValueStr;
                    g_returnFlag = false; g_returnValueStr = "";
                    executeBlock(startLine + 1, endLine);
                    string result = g_returnFlag ? g_returnValueStr : "";
                    lineIndex = savedLine;
                    g_returnFlag = savedReturnFlag;
                    g_returnValueStr = savedReturnValue;
                    intVars = oldInts; strVars = oldStrs; doubleVars = oldDoubles; boolVars = oldBools;
                    intArrays = oldIntArrays; strArrays = oldStrArrays; doubleArrays = oldDoubleArrays;
                    return result;
                };
                lineIndex = endLine;
            } else {
                // open paren found but no close paren - treat as no-param func
                int startLine = lineIndex;
                int endLine = findMatchingEnd(lineIndex, "func", "endfunc");
                functions[funcName] = [startLine, endLine](vector<string> params) -> string {
                    IntVarMap oldInts = intVars; StrVarMap oldStrs = strVars;
                    DoubleVarMap oldDoubles = doubleVars; BoolVarMap oldBools = boolVars;
                    IntArrayMap oldIntArrays = intArrays; StrArrayMap oldStrArrays = strArrays;
                    DoubleArrayMap oldDoubleArrays = doubleArrays;
                    for (int i = 0; i < (int)params.size(); i++) setVariable("arg" + to_string(i), params[i]);
                    int savedLine = lineIndex;
                    bool savedReturnFlag = g_returnFlag;
                    string savedReturnValue = g_returnValueStr;
                    g_returnFlag = false; g_returnValueStr = "";
                    executeBlock(startLine + 1, endLine);
                    string result = g_returnFlag ? g_returnValueStr : "";
                    lineIndex = savedLine;
                    g_returnFlag = savedReturnFlag;
                    g_returnValueStr = savedReturnValue;
                    intVars = oldInts; strVars = oldStrs; doubleVars = oldDoubles; boolVars = oldBools;
                    intArrays = oldIntArrays; strArrays = oldStrArrays; doubleArrays = oldDoubleArrays;
                    return result;
                };
                lineIndex = endLine;
            }
        } else {
            // No parentheses - func name or space-separated params
            int startLine = lineIndex;
            int endLine = findMatchingEnd(lineIndex, "func", "endfunc");
            functions[funcName] = [startLine, endLine](vector<string> params) -> string {
                IntVarMap oldInts = intVars; StrVarMap oldStrs = strVars;
                DoubleVarMap oldDoubles = doubleVars; BoolVarMap oldBools = boolVars;
                IntArrayMap oldIntArrays = intArrays; StrArrayMap oldStrArrays = strArrays;
                DoubleArrayMap oldDoubleArrays = doubleArrays;
                for (int i = 0; i < (int)params.size(); i++) setVariable("arg" + to_string(i), params[i]);
                int savedLine = lineIndex;
                bool savedReturnFlag = g_returnFlag;
                string savedReturnValue = g_returnValueStr;
                g_returnFlag = false; g_returnValueStr = "";
                executeBlock(startLine + 1, endLine);
                string result = g_returnFlag ? g_returnValueStr : "";
                lineIndex = savedLine;
                g_returnFlag = savedReturnFlag;
                g_returnValueStr = savedReturnValue;
                intVars = oldInts; strVars = oldStrs; doubleVars = oldDoubles; boolVars = oldBools;
                intArrays = oldIntArrays; strArrays = oldStrArrays; doubleArrays = oldDoubleArrays;
                return result;
            };
            lineIndex = endLine;
        }
    }

    // ============ CALL FUNCTION ============
    else if (lowerCmd == "call") {
        string rest = afterCmd; rest = trim(rest);
        size_t openParen = rest.find('(');
        string funcName;
        vector<string> args;
        if (openParen != string::npos) {
            funcName = trim(rest.substr(0, openParen));
            int depth = 1; size_t i = openParen + 1; size_t argsStart = i;
            for (; i < rest.length() && depth > 0; i++) { if (rest[i] == '(') depth++; else if (rest[i] == ')') depth--; }
            string argsStr = rest.substr(argsStart, (i - 1) - argsStart);
            if (!trim(argsStr).empty()) { args = splitArgsTopLevel(argsStr); for (int j = 0; j < (int)args.size(); j++) args[j] = evalArgToken(args[j]); }
        } else {
            stringstream rs(rest); rs >> funcName; string arg;
            while (rs >> arg) args.push_back(evalArgToken(arg));
        }
        if (functions.count(funcName)) functions[funcName](args);
        else printError("Function not found: " + funcName);
    }

    // ============ RETURN ============
    else if (lowerCmd == "return") {
        string val = afterCmd; val = trim(val);
        if (!val.empty() && toLower(val).find("call") != string::npos) val = trim(substituteCallExprs(val));
        if (val.empty()) g_returnValueStr = "";
        else if (isCallExpr(val)) g_returnValueStr = evalCallExpr(val);
        else if (val[0] == '[' && val[val.length()-1] == ']') g_returnValueStr = val;
        else if (intArrays.count(val) || strArrays.count(val) || doubleArrays.count(val)) g_returnValueStr = getValueAsString(val);
        else if (val[0] == '"' && val.length() >= 2 && val[val.length()-1] == '"') g_returnValueStr = val;
        else if (strVars.count(val) && !intVars.count(val) && !doubleVars.count(val) && !boolVars.count(val)) g_returnValueStr = "\"" + strVars[val] + "\"";
        else if (val == "true" || val == "TRUE" || val == "yes" || val == "false" || val == "FALSE" || val == "no")
            g_returnValueStr = (val == "true" || val == "TRUE" || val == "yes") ? "true" : "false";
        else if (looksLikeComparisonExpr(val) || val.find("&&") != string::npos || val.find("||") != string::npos)
            g_returnValueStr = evaluateCondition(val) ? "true" : "false";
        else if (looksLikeArithmeticExpr(val) || isNumber(val) || intVars.count(val) || doubleVars.count(val) || boolVars.count(val)) {
            double result = evalExprForPrint(val);
            g_returnValueStr = (result == (long long)result) ? to_string((long long)result) : to_string(result);
        }
        else g_returnValueStr = "\"" + val + "\"";
        g_returnFlag = true;
    }

    // ============ INCLUDE ============
    else if (lowerCmd == "include") {
        string filename; ss >> filename; filename = getValueAsString(filename);
        if (fileExists(filename)) {
            vector<string> includeLines;
            ifstream file(filename.c_str()); string line;
            while (getline(file, line)) includeLines.push_back(line);
            file.close();
            programLines.insert(programLines.begin() + lineIndex + 1, includeLines.begin(), includeLines.end());
        } else {
            printError("Include file not found: " + filename);
        }
    }

    // ============ VARS ============
    else if (lowerCmd == "vars") {
        cout << colorize("=== INTEGER VARIABLES ===", COLOR_YELLOW) << endl;
        for (auto it = intVars.begin(); it != intVars.end(); ++it) {
            if (constMap.count(it->first)) cout << "  const " << it->first << " = " << it->second << " (int)" << endl;
            else cout << "  " << it->first << " = " << it->second << " (int)" << endl;
        }
        cout << colorize("=== FLOAT VARIABLES ===", COLOR_YELLOW) << endl;
        for (auto it = doubleVars.begin(); it != doubleVars.end(); ++it) {
            if (!intVars.count(it->first) && !systemVariables.count(it->first)) {
                if (constMap.count(it->first)) cout << "  const " << it->first << " = " << it->second << " (float)" << endl;
                else cout << "  " << it->first << " = " << it->second << " (float)" << endl;
            }
        }
        cout << colorize("=== STRING VARIABLES ===", COLOR_YELLOW) << endl;
        for (auto it = strVars.begin(); it != strVars.end(); ++it) {
            if (!systemVariables.count(it->first)) {
                if (constMap.count(it->first)) cout << "  const " << it->first << " = \"" << it->second << "\" (string)" << endl;
                else cout << "  " << it->first << " = \"" << it->second << "\" (string)" << endl;
            }
        }
        cout << colorize("=== BOOLEAN VARIABLES ===", COLOR_YELLOW) << endl;
        for (auto it = boolVars.begin(); it != boolVars.end(); ++it) {
            if (!intVars.count(it->first) && !strVars.count(it->first) && !doubleVars.count(it->first)) {
                if (constMap.count(it->first)) cout << "  const " << it->first << " = " << (it->second ? "true" : "false") << " (bool)" << endl;
                else cout << "  " << it->first << " = " << (it->second ? "true" : "false") << " (bool)" << endl;
            }
        }
        cout << colorize("=== INTEGER ARRAYS ===", COLOR_YELLOW) << endl;
        for (auto it = intArrays.begin(); it != intArrays.end(); ++it) {
            cout << "  " << it->first << " = [";
            for (int i = 0; i < (int)it->second.size(); i++) { if (i > 0) cout << ", "; cout << it->second[i]; }
            cout << "] (int[])" << endl;
        }
        cout << colorize("=== FLOAT ARRAYS ===", COLOR_YELLOW) << endl;
        for (auto it = doubleArrays.begin(); it != doubleArrays.end(); ++it) {
            cout << "  " << it->first << " = [";
            for (int i = 0; i < (int)it->second.size(); i++) { if (i > 0) cout << ", "; cout << it->second[i]; }
            cout << "] (float[])" << endl;
        }
        cout << colorize("=== STRING ARRAYS ===", COLOR_YELLOW) << endl;
        for (auto it = strArrays.begin(); it != strArrays.end(); ++it) {
            cout << "  " << it->first << " = [";
            for (int i = 0; i < (int)it->second.size(); i++) { if (i > 0) cout << ", "; cout << "\"" << it->second[i] << "\""; }
            cout << "] (string[])" << endl;
        }
    }

    // ============ CLEAR_VARS ============
    else if (lowerCmd == "clear_vars") {
        intVars.clear(); strVars.clear(); doubleVars.clear(); boolVars.clear();
        intArrays.clear(); strArrays.clear(); doubleArrays.clear(); constMap.clear();
        initSystemVariables();
        cout << "All variables cleared." << endl;
    }

    // ============ BUILD COMMAND ============
    else if (lowerCmd == "compile") {
        if (commandArgs.empty()) { printWarning("compile requires a .mini source file."); }
        else {
            string source = getValueAsString(commandArgs[0]);
            string output = source;
            size_t dot = output.rfind('.');
            if (dot != string::npos) output = output.substr(0, dot);
            output += ".exe";
            compileMiniProgram(source, output);
        }
    }

    // ============ UNKNOWN COMMAND ============
    else if (!lowerCmd.empty() && lowerCmd != "endif" && lowerCmd != "end" &&
             lowerCmd != "endfunc" && lowerCmd != "else" && lowerCmd != "endwhile" &&
             lowerCmd != "endfor" && lowerCmd != "endrepeat" && lowerCmd != "endforeach" &&
             lowerCmd != "elif" && lowerCmd != "}") {
        if (!executePluginCommand(cmd, afterCmd)) printWarning("Unknown command: " + cmd);
    }
}

// ============================================================================================
//                                    EXECUTE BLOCK
// ============================================================================================
void executeBlock(int start, int end) {
    int idx = start;
    while (idx < end) {
        if (g_stopFlag) return;
        if (g_breakFlag || g_continueFlag || g_returnFlag) return;
        int oldIdx = idx;
        lineIndex = idx;
        const string& line = programLines[idx];
        string stripped = stripComments(line);
        if (!stripped.empty() && stripped[0] != ';') executeLine(line);
        if (g_breakFlag || g_continueFlag || g_returnFlag) return;
        idx = lineIndex;
        if (idx == oldIdx) idx++;
    }
}

// ============================================================================================
//                                    RUN PROGRAM
// ============================================================================================
void runProgram() {
    normalizeProgramComments(programLines);
    programStartTime = chrono::steady_clock::now();
    lineIndex = 0;
    g_stopFlag = false;
    totalLines = (int)programLines.size();
    initSystemVariables();

    if (!quietMode) printInfo("Starting program execution...");
    if (debugMode) printDebug("Debug mode enabled");
    if (traceMode) printDebug("Trace mode enabled");

    while (lineIndex < (int)programLines.size()) {
        if (g_stopFlag) break;
        int oldLine = lineIndex;
        string line = programLines[lineIndex];
        string stripped = stripComments(line);
        if (!stripped.empty() && stripped[0] != ';') executeLine(line);
        if (lineIndex == oldLine) lineIndex++;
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
