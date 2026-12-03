#include "builtins.h"
#include "values.h"
#include "errors.h"
#include "math_extra.h"
#include "filesystem_ops.h"
#include "graphics.h"
#include "random_extra.h"
#include "input_events.h"
#include "editor.h"

#ifndef M_E
#define M_E 2.71828182845904523536
#endif

// ============================================================================================
//                                    PRINT FUNCTIONS
// ============================================================================================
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
            cout << renderColorTags(getValueAsString(tok));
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
//                                    INPUT FUNCTIONS
// ============================================================================================
void builtin_input(vector<string> args) {
    if (!args.empty()) {
        cout << getValueAsString(args[0]);
    }
    string val;
    getline(cin, val);
    val = trim(val);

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
    if (!args.empty()) cout << getValueAsString(args[0]);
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
    if (!args.empty()) cout << getValueAsString(args[0]);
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
    if (!args.empty()) cout << getValueAsString(args[0]);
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
    if (!args.empty()) cout << getValueAsString(args[0]);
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
//                                    SYSTEM FUNCTIONS
// ============================================================================================
void builtin_clear(vector<string> args) {
    (void)args;
    clearScreen();
    if (interactiveMode) {
        cout << colorize(MINI_VERSION_FULL, COLOR_BRIGHT_CYAN) << endl;
        cout << colorize("Type 'help' for commands, 'exit' to quit", COLOR_BRIGHT_CYAN) << endl;
        cout << endl;
    }
}

void builtin_cd(vector<string> args) {
    string rawPath;
    for (size_t i = 0; i < args.size(); ++i) {
        if (i) rawPath += " ";
        rawPath += args[i];
    }
    rawPath = trim(rawPath);

    // Match normal shell behaviour: bare `cd` returns to the user's home folder.
    if (rawPath.empty()) {
        const char* home = getenv("HOME");
#ifdef _WIN32
        if (!home || !*home) home = getenv("USERPROFILE");
#endif
        if (home && *home) rawPath = home;
        else {
            printWarning("cd requires a path (home directory is unavailable).");
            return;
        }
    } else {
        // Decode quoted paths but preserve unquoted paths containing spaces.
        if ((rawPath.size() >= 2 && rawPath.front() == '\"' && rawPath.back() == '\"') ||
            (rawPath.size() >= 2 && rawPath.front() == '\'' && rawPath.back() == '\'')) {
            rawPath = getValueAsString(rawPath);
        } else if (strVars.count(rawPath)) {
            rawPath = strVars[rawPath];
        }
    }

    if (!rawPath.empty() && rawPath[0] == '~') {
        const char* home = getenv("HOME");
#ifdef _WIN32
        if (!home || !*home) home = getenv("USERPROFILE");
#endif
        if (home && *home) rawPath = string(home) + rawPath.substr(1);
    }

    if (changeDirectory(rawPath)) {
        currentDirectory = getCurrentDirectory();
        cout << currentDirectory << endl;
    } else {
        printError("Cannot change directory to: " + rawPath);
    }
}

void builtin_pwd(vector<string> args) {
    (void)args;
    currentDirectory = getCurrentDirectory();
    cout << currentDirectory << endl;
}

void builtin_edit(vector<string> args) {
    if (args.empty()) { printWarning("edit requires a filename."); return; }
    string path = getValueAsString(args[0]);
    editFileInConsole(path);
}

void builtin_key_pressed(vector<string> args) {
    bool pressed = !args.empty() && miniKeyDown(getValueAsString(args[0]));
    boolVars["key_pressed"] = pressed;
    intVars["key_pressed"] = pressed ? 1 : 0;
}

void builtin_mouse_pressed(vector<string> args) {
    updateInputEvents();
    bool pressed = !args.empty() && miniMouseDown(getValueAsString(args[0]));
    boolVars["mouse_pressed"] = pressed;
    intVars["mouse_pressed"] = pressed ? 1 : 0;
}

void builtin_mouse_clicked(vector<string> args) {
    updateInputEvents();
    bool clicked = !args.empty() && miniMouseClicked(getValueAsString(args[0]));
    boolVars["mouse_clicked"] = clicked;
    intVars["mouse_clicked"] = clicked ? 1 : 0;
}

void builtin_mouse_position(vector<string> args) {
    (void)args;
    updateInputEvents();
}

void builtin_rand(vector<string> args) {
    seedRandom();
    int result;
    if (args.size() > 0) {
        int maxVal = parseInt(getValueAsString(args[0]));
        result = (maxVal > 0) ? randomInt(0, maxVal - 1) : 0;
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
        if (minVal > maxVal) { int t = minVal; minVal = maxVal; maxVal = t; }
        int result = (minVal < maxVal) ? randomInt(minVal, maxVal) : minVal;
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
    if (args.size() >= 2) {
        double minVal = parseDouble(getValueAsString(args[0]));
        double maxVal = parseDouble(getValueAsString(args[1]));
        double result = (minVal < maxVal) ? randomDouble(minVal, maxVal) : minVal;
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
    if (args.size() > 0) sleepMillis(parseInt(getValueAsString(args[0])));
}

void builtin_sleep_sec(vector<string> args) {
    if (args.size() > 0) sleepSeconds(parseDouble(getValueAsString(args[0])));
}

void builtin_wait(vector<string> args) {
    if (args.empty()) {
        printWarning("wait requires an event, for example: wait key a or wait mouse right");
        return;
    }
    string type = toLower(getValueAsString(args[0]));
    string target = args.size() >= 2 ? getValueAsString(args[1]) : "";
    if (type == "key" || type == "keyboard" || type == "keybord") {
        if (target.empty()) { printWarning("wait key requires a key name"); return; }
        miniWaitForKey(target);
        return;
    }
    if (type == "mouse" || type == "mouse_click" || type == "click") {
        if (target.empty()) { printWarning("wait mouse requires left, right, or middle"); return; }
        while (!g_stopFlag) {
            updateInputEvents();
            if (miniMouseClicked(target)) return;
            sleepMillis(10);
        }
        return;
    }
    if (type == "mouse_pressed") {
        if (target.empty()) { printWarning("wait mouse_pressed requires left, right, or middle"); return; }
        while (!g_stopFlag && !miniMouseDown(target)) { updateInputEvents(); sleepMillis(10); }
        return;
    }
    printWarning("Unknown wait event: " + type);
}

void builtin_stop(vector<string> args) {
    (void)args;
    g_stopFlag = true;
}

void builtin_gotoxy(vector<string> args) {
    if (args.size() >= 2) gotoxy(parseInt(getValueAsString(args[0])), parseInt(getValueAsString(args[1])));
}

void builtin_color(vector<string> args) {
    if (args.size() > 0) setColor(parseInt(getValueAsString(args[0])));
}

void builtin_key(vector<string> args) {
    (void)args;
    char ch = (char)getch_noblock();
    intVars["key"] = (ch < 0) ? 0 : ch;
    strVars["key"] = (ch < 0) ? "" : string(1, ch);
}

void builtin_key_wait(vector<string> args) {
    (void)args;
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
    (void)args; exit(0); }

// ============================================================================================
//                                    STRING FUNCTIONS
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
        strVars["substr"] = substring(getValueAsString(args[0]), parseInt(getValueAsString(args[1])), parseInt(getValueAsString(args[2])));
    }
}

void builtin_str_replace(vector<string> args) {
    if (args.size() >= 3) {
        strVars["replace"] = replaceAll(getValueAsString(args[0]), getValueAsString(args[1]), getValueAsString(args[2]));
    }
}

void builtin_str_contains(vector<string> args) {
    if (args.size() >= 2) {
        bool result = contains(getValueAsString(args[0]), getValueAsString(args[1]));
        intVars["contains"] = result ? 1 : 0;
        boolVars["contains"] = result;
    }
}

void builtin_str_find(vector<string> args) {
    if (args.size() >= 2) {
        size_t pos = getValueAsString(args[0]).find(getValueAsString(args[1]));
        intVars["find"] = (pos == string::npos) ? -1 : (int)pos;
    }
}

void builtin_str_starts_with(vector<string> args) {
    if (args.size() >= 2) {
        bool result = startsWith(getValueAsString(args[0]), getValueAsString(args[1]));
        boolVars["starts_with"] = result;
        intVars["starts_with"] = result ? 1 : 0;
    }
}

void builtin_str_ends_with(vector<string> args) {
    if (args.size() >= 2) {
        bool result = endsWith(getValueAsString(args[0]), getValueAsString(args[1]));
        boolVars["ends_with"] = result;
        intVars["ends_with"] = result ? 1 : 0;
    }
}

void builtin_str_trim(vector<string> args) {
    if (args.size() >= 1) strVars["trim"] = trim(getValueAsString(args[0]));
}

void builtin_str_upper(vector<string> args) {
    if (args.size() >= 1) strVars["upper"] = toUpper(getValueAsString(args[0]));
}

void builtin_str_lower(vector<string> args) {
    if (args.size() >= 1) strVars["lower"] = toLower(getValueAsString(args[0]));
}

void builtin_str_capitalize(vector<string> args) {
    if (args.size() >= 1) strVars["capitalize"] = capitalize(getValueAsString(args[0]));
}

void builtin_str_repeat(vector<string> args) {
    if (args.size() >= 2) strVars["repeat"] = repeat(getValueAsString(args[0]), parseInt(getValueAsString(args[1])));
}

void builtin_str_split(vector<string> args) {
    if (args.size() >= 2) {
        strArrays["split"] = splitString(getValueAsString(args[0]), getValueAsString(args[1]));
        intVars["split_size"] = (int)strArrays["split"].size();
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
            for (int i = 0; i < (int)intArrays[arrName].size(); i++) temp.push_back(to_string(intArrays[arrName][i]));
            strVars["join"] = join(temp, delim);
        } else if (doubleArrays.count(arrName)) {
            vector<string> temp;
            for (int i = 0; i < (int)doubleArrays[arrName].size(); i++) temp.push_back(to_string(doubleArrays[arrName][i]));
            strVars["join"] = join(temp, delim);
        }
    }
}

void builtin_len(vector<string> args) {
    if (args.size() >= 1) {
        string var = args[0];
        if (strVars.count(var)) { intVars["len"] = (int)strVars[var].length(); doubleVars["len"] = (double)strVars[var].length(); }
        else if (intArrays.count(var)) { intVars["len"] = (int)intArrays[var].size(); doubleVars["len"] = (double)intArrays[var].size(); }
        else if (strArrays.count(var)) { intVars["len"] = (int)strArrays[var].size(); doubleVars["len"] = (double)strArrays[var].size(); }
        else if (doubleArrays.count(var)) { intVars["len"] = (int)doubleArrays[var].size(); doubleVars["len"] = (double)doubleArrays[var].size(); }
        else { intVars["len"] = 0; doubleVars["len"] = 0.0; }
    }
}

// v4.0.0 new string functions
void builtin_str_reverse(vector<string> args) {
    if (args.size() >= 1) {
        string val = getValueAsString(args[0]);
        string reversed = string(val.rbegin(), val.rend());
        strVars["reverse"] = reversed;
    }
}

void builtin_str_count(vector<string> args) {
    if (args.size() >= 2) {
        string s = getValueAsString(args[0]);
        string sub = getValueAsString(args[1]);
        int count = 0;
        size_t pos = 0;
        while ((pos = s.find(sub, pos)) != string::npos) {
            count++;
            pos += sub.length();
        }
        intVars["count"] = count;
    }
}

void builtin_str_index_of(vector<string> args) {
    if (args.size() >= 2) {
        size_t pos = getValueAsString(args[0]).find(getValueAsString(args[1]));
        intVars["index_of"] = (pos == string::npos) ? -1 : (int)pos;
    }
}

// ============================================================================================
//                                    MATH FUNCTIONS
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
        double d = parseDouble(getValueAsString(args[0]));
        doubleVars["sin"] = sinDeg(d);
        intVars["sin"] = (int)(sinDeg(d) * 1000);
    }
}

void builtin_math_cos_deg(vector<string> args) {
    if (args.size() >= 1) {
        double d = parseDouble(getValueAsString(args[0]));
        doubleVars["cos"] = cosDeg(d);
        intVars["cos"] = (int)(cosDeg(d) * 1000);
    }
}

void builtin_math_tan_deg(vector<string> args) {
    if (args.size() >= 1) {
        double d = parseDouble(getValueAsString(args[0]));
        doubleVars["tan"] = tanDeg(d);
        intVars["tan"] = (int)(tanDeg(d) * 1000);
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
        double mn = parseDouble(getValueAsString(args[1]));
        double mx = parseDouble(getValueAsString(args[2]));
        doubleVars["clamp"] = clamp(x, mn, mx);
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

// v4.0.0 new math functions
void builtin_math_log(vector<string> args) {
    if (args.size() >= 1) {
        double x = parseDouble(getValueAsString(args[0]));
        double base = (args.size() >= 2) ? parseDouble(getValueAsString(args[1])) : M_E;
        if (x > 0 && base > 0 && base != 1.0) {
            doubleVars["log_result"] = log(x) / log(base);
            intVars["log_result"] = (int)doubleVars["log_result"];
        }
    }
}

void builtin_math_log2(vector<string> args) {
    if (args.size() >= 1) {
        double x = parseDouble(getValueAsString(args[0]));
        if (x > 0) {
            doubleVars["log_result"] = log2(x);
            intVars["log_result"] = (int)doubleVars["log_result"];
        }
    }
}

void builtin_math_log10(vector<string> args) {
    if (args.size() >= 1) {
        double x = parseDouble(getValueAsString(args[0]));
        if (x > 0) {
            doubleVars["log_result"] = log10(x);
            intVars["log_result"] = (int)doubleVars["log_result"];
        }
    }
}

void builtin_math_sign(vector<string> args) {
    if (args.size() >= 1) {
        double x = parseDouble(getValueAsString(args[0]));
        doubleVars["sign"] = (x > 0) ? 1.0 : ((x < 0) ? -1.0 : 0.0);
        intVars["sign"] = (int)doubleVars["sign"];
    }
}

// ============================================================================================
//                                    ARRAY FUNCTIONS
// ============================================================================================
void builtin_array_push(vector<string> args) {
    if (args.size() >= 2) {
        intArrays[args[0]].push_back(parseInt(getValueAsString(args[1])));
    }
}

void builtin_array_push_str(vector<string> args) {
    if (args.size() >= 2) {
        strArrays[args[0]].push_back(getValueAsString(args[1]));
    }
}

void builtin_array_push_float(vector<string> args) {
    if (args.size() >= 2) {
        doubleArrays[args[0]].push_back(parseDouble(getValueAsString(args[1])));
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
        if (intArrays.count(arrName)) size = (int)intArrays[arrName].size();
        else if (strArrays.count(arrName)) size = (int)strArrays[arrName].size();
        else if (doubleArrays.count(arrName)) size = (int)doubleArrays[arrName].size();
        intVars["size"] = size;
        doubleVars["size"] = size;
    }
}

void builtin_array_sort(vector<string> args) {
    if (args.size() >= 1) {
        string arrName = args[0];
        if (intArrays.count(arrName)) sort(intArrays[arrName].begin(), intArrays[arrName].end());
        else if (strArrays.count(arrName)) sort(strArrays[arrName].begin(), strArrays[arrName].end());
        else if (doubleArrays.count(arrName)) sort(doubleArrays[arrName].begin(), doubleArrays[arrName].end());
    }
}

void builtin_array_reverse(vector<string> args) {
    if (args.size() >= 1) {
        string arrName = args[0];
        if (intArrays.count(arrName)) reverse(intArrays[arrName].begin(), intArrays[arrName].end());
        else if (strArrays.count(arrName)) reverse(strArrays[arrName].begin(), strArrays[arrName].end());
        else if (doubleArrays.count(arrName)) reverse(doubleArrays[arrName].begin(), doubleArrays[arrName].end());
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
                if (intArrays[arrName][i] == target) { found = true; break; }
            }
        } else if (strArrays.count(arrName)) {
            string target = getValueAsString(value);
            for (int i = 0; i < (int)strArrays[arrName].size(); i++) {
                if (strArrays[arrName][i] == target) { found = true; break; }
            }
        } else if (doubleArrays.count(arrName)) {
            double target = parseDouble(getValueAsString(value));
            for (int i = 0; i < (int)doubleArrays[arrName].size(); i++) {
                if (abs(doubleArrays[arrName][i] - target) < 0.0001) { found = true; break; }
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

void builtin_array_index_of(vector<string> args) {
    if (args.size() >= 2) {
        string arrName = args[0];
        int result = -1;
        if (intArrays.count(arrName)) {
            int target = parseInt(getValueAsString(args[1]));
            for (int i = 0; i < (int)intArrays[arrName].size(); i++) {
                if (intArrays[arrName][i] == target) { result = i; break; }
            }
        } else if (strArrays.count(arrName)) {
            string target = getValueAsString(args[1]);
            for (int i = 0; i < (int)strArrays[arrName].size(); i++) {
                if (strArrays[arrName][i] == target) { result = i; break; }
            }
        }
        intVars["index_of"] = result;
    }
}

// ============================================================================================
//                                    DICTIONARY FUNCTIONS
// ============================================================================================
void builtin_dict_set(vector<string> args) {
    if (args.size() >= 3) {
        string dictName = args[0];
        string key = getValueAsString(args[1]);
        string value = getValueAsString(args[2]);
        vector<pair<string,string>>& d = dictionaries[dictName];
        for (int i = 0; i < (int)d.size(); i++) {
            if (d[i].first == key) { d[i].second = value; return; }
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
    }
}

void builtin_dict_remove(vector<string> args) {
    if (args.size() >= 2) {
        string dictName = args[0];
        string key = getValueAsString(args[1]);
        if (dictionaries.count(dictName)) {
            vector<pair<string,string>>& d = dictionaries[dictName];
            for (int i = 0; i < (int)d.size(); i++) {
                if (d[i].first == key) { d.erase(d.begin() + i); return; }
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
                if (dictionaries[dictName][i].first == key) { boolVars["dict_contains"] = true; break; }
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
    if (args.size() >= 1) dictionaries[args[0]].clear();
}

// ============================================================================================
//                                    FILE FUNCTIONS
// ============================================================================================
void builtin_file_read(vector<string> args) {
    if (args.size() >= 1) {
        string filename = getValueAsString(args[0]);
        string content = readFile(filename);
        bool exists = fileExists(filename);
        strVars["file_content"] = content;
        intVars["file_size"] = exists ? (int)fileSize(filename) : 0;
        intVars["file_exists"] = exists ? 1 : 0;
        boolVars["file_exists"] = exists;
        doubleVars["file_size"] = exists ? (double)fileSize(filename) : 0.0;
    }
}

void builtin_file_write(vector<string> args) {
    if (args.size() < 2) { boolVars["file_written"] = false; intVars["file_written"] = 0; return; }
    string path = getValueAsString(args[0]);
    string content;
    for (size_t i = 1; i < args.size(); ++i) {
        if (i > 1) content += " ";
        content += getValueAsString(args[i]);
    }
    bool ok = writeFile(path, content);
    boolVars["file_written"] = ok;
    intVars["file_written"] = ok ? 1 : 0;
}

void builtin_file_append(vector<string> args) {
    if (args.size() >= 2) {
        string content;
        for (size_t i = 1; i < args.size(); ++i) {
            if (i > 1) content += " ";
            content += getValueAsString(args[i]);
        }
        bool result = appendFile(getValueAsString(args[0]), content);
        intVars["file_appended"] = result ? 1 : 0;
        boolVars["file_appended"] = result;
    }
}

void builtin_file_exists(vector<string> args) {
    if (args.size() >= 1) {
        boolVars["file_exists"] = fileExists(getValueAsString(args[0]));
        intVars["file_exists"] = fileExists(getValueAsString(args[0])) ? 1 : 0;
    }
}

void builtin_file_size(vector<string> args) {
    if (args.size() >= 1) {
        intVars["file_size"] = (int)fileSize(getValueAsString(args[0]));
        doubleVars["file_size"] = fileSize(getValueAsString(args[0]));
    }
}

void builtin_file_delete(vector<string> args) {
    if (args.size() >= 1) {
        boolVars["file_deleted"] = deleteFile(getValueAsString(args[0]));
        intVars["file_deleted"] = boolVars["file_deleted"] ? 1 : 0;
    }
}

void builtin_file_copy(vector<string> args) {
    if (args.size() >= 2) {
        boolVars["file_copied"] = copyFile(getValueAsString(args[0]), getValueAsString(args[1]));
        intVars["file_copied"] = boolVars["file_copied"] ? 1 : 0;
    }
}

void builtin_file_move(vector<string> args) {
    if (args.size() >= 2) {
        boolVars["file_moved"] = moveFile(getValueAsString(args[0]), getValueAsString(args[1]));
        intVars["file_moved"] = boolVars["file_moved"] ? 1 : 0;
    }
}

void builtin_file_list(vector<string> args) {
    if (args.size() >= 1) {
        strArrays["files"] = listFiles(getValueAsString(args[0]));
        intVars["file_count"] = (int)strArrays["files"].size();
    }
}

// ============================================================================================
//                                    SYSTEM FUNCTIONS
// ============================================================================================
void builtin_system(vector<string> args) {
    if (args.size() >= 1) {
        int result = system(getValueAsString(args[0]).c_str());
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
    (void)args;
    strVars["time"] = getCurrentDateTime();
}

void builtin_clock(vector<string> args) {
    (void)args;
    auto now = chrono::steady_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(now - programStartTime);
    doubleVars["clock"] = (double)duration.count();
    intVars["clock"] = (int)duration.count();
}

// ============================================================================================
//                                    v4.0.0 COLLECTION HIGHER-ORDER FUNCTIONS
// ============================================================================================
void builtin_map_func(vector<string> args) {
    // map(arrName, funcName) - stores result in "map_result" array
    if (args.size() >= 2) {
        string arrName = args[0];
        string funcName = args[1];
        if (functions.count(funcName)) {
            vector<string> result;
            vector<string> items;
            if (intArrays.count(arrName)) {
                for (int i = 0; i < (int)intArrays[arrName].size(); i++) items.push_back(to_string(intArrays[arrName][i]));
            } else if (strArrays.count(arrName)) {
                items = strArrays[arrName];
            } else if (doubleArrays.count(arrName)) {
                for (int i = 0; i < (int)doubleArrays[arrName].size(); i++) items.push_back(to_string(doubleArrays[arrName][i]));
            }
            for (int i = 0; i < (int)items.size(); i++) {
                vector<string> callArgs = { items[i] };
                result.push_back(functions[funcName](callArgs));
            }
            strArrays["map_result"] = result;
            intVars["map_size"] = (int)result.size();
        }
    }
}

void builtin_filter_func(vector<string> args) {
    if (args.size() >= 2) {
        string arrName = args[0];
        string funcName = args[1];
        if (functions.count(funcName)) {
            vector<string> result;
            vector<string> items;
            if (intArrays.count(arrName)) {
                for (int i = 0; i < (int)intArrays[arrName].size(); i++) items.push_back(to_string(intArrays[arrName][i]));
            } else if (strArrays.count(arrName)) {
                items = strArrays[arrName];
            } else if (doubleArrays.count(arrName)) {
                for (int i = 0; i < (int)doubleArrays[arrName].size(); i++) items.push_back(to_string(doubleArrays[arrName][i]));
            }
            for (int i = 0; i < (int)items.size(); i++) {
                vector<string> callArgs = { items[i] };
                string res = functions[funcName](callArgs);
                if (res == "true" || res == "1" || (isNumber(res) && parseDouble(res) != 0)) {
                    result.push_back(items[i]);
                }
            }
            strArrays["filter_result"] = result;
            intVars["filter_size"] = (int)result.size();
        }
    }
}

void builtin_reduce_func(vector<string> args) {
    if (args.size() >= 3) {
        string arrName = args[0];
        string funcName = args[1];
        string initial = getValueAsString(args[2]);
        if (functions.count(funcName)) {
            string accumulator = initial;
            vector<string> items;
            if (intArrays.count(arrName)) {
                for (int i = 0; i < (int)intArrays[arrName].size(); i++) items.push_back(to_string(intArrays[arrName][i]));
            } else if (strArrays.count(arrName)) {
                items = strArrays[arrName];
            } else if (doubleArrays.count(arrName)) {
                for (int i = 0; i < (int)doubleArrays[arrName].size(); i++) items.push_back(to_string(doubleArrays[arrName][i]));
            }
            for (int i = 0; i < (int)items.size(); i++) {
                vector<string> callArgs = { accumulator, items[i] };
                accumulator = functions[funcName](callArgs);
            }
            strVars["reduce_result"] = accumulator;
            if (isNumber(accumulator)) {
                doubleVars["reduce_result"] = parseDouble(accumulator);
                intVars["reduce_result"] = (int)parseDouble(accumulator);
            }
        }
    }
}

void builtin_for_each(vector<string> args) {
    if (args.size() >= 2) {
        string arrName = args[0];
        string funcName = args[1];
        if (functions.count(funcName)) {
            vector<string> items;
            if (intArrays.count(arrName)) {
                for (int i = 0; i < (int)intArrays[arrName].size(); i++) items.push_back(to_string(intArrays[arrName][i]));
            } else if (strArrays.count(arrName)) {
                items = strArrays[arrName];
            } else if (doubleArrays.count(arrName)) {
                for (int i = 0; i < (int)doubleArrays[arrName].size(); i++) items.push_back(to_string(doubleArrays[arrName][i]));
            }
            for (int i = 0; i < (int)items.size(); i++) {
                vector<string> callArgs = { items[i] };
                functions[funcName](callArgs);
            }
        }
    }
}

void builtin_find_func(vector<string> args) {
    if (args.size() >= 2) {
        string arrName = args[0];
        string funcName = args[1];
        if (functions.count(funcName)) {
            vector<string> items;
            if (intArrays.count(arrName)) {
                for (int i = 0; i < (int)intArrays[arrName].size(); i++) items.push_back(to_string(intArrays[arrName][i]));
            } else if (strArrays.count(arrName)) {
                items = strArrays[arrName];
            } else if (doubleArrays.count(arrName)) {
                for (int i = 0; i < (int)doubleArrays[arrName].size(); i++) items.push_back(to_string(doubleArrays[arrName][i]));
            }
            strVars["find_result"] = "";
            intVars["find_index"] = -1;
            for (int i = 0; i < (int)items.size(); i++) {
                vector<string> callArgs = { items[i] };
                string res = functions[funcName](callArgs);
                if (res == "true" || res == "1" || (isNumber(res) && parseDouble(res) != 0)) {
                    strVars["find_result"] = items[i];
                    intVars["find_index"] = i;
                    if (isNumber(items[i])) {
                        doubleVars["find_result"] = parseDouble(items[i]);
                    }
                    break;
                }
            }
        }
    }
}

void builtin_assert_func(vector<string> args) {
    if (args.size() >= 1) {
        string condStr = args[0];
        bool result = evaluateCondition(condStr);
        if (!result) {
            string msg = (args.size() >= 2) ? getValueAsString(args[1]) : "Assertion failed";
            printError("ASSERT: " + msg);
        }
    }
}

void builtin_md5(vector<string> args) {
    if (args.size() >= 1) strVars["hash_result"] = md5Hash(getValueAsString(args[0]));
}

void builtin_sha1(vector<string> args) {
    if (args.size() >= 1) strVars["hash_result"] = sha1Hash(getValueAsString(args[0]));
}

void builtin_hash(vector<string> args) {
    if (args.size() >= 1) {
        string val = getValueAsString(args[0]);
        intVars["hash_result"] = (int)(hashDJB2(val) & 0x7FFFFFFF);
    }
}

// ============================================================================================
//                                    HELP FUNCTION (v4.0.0)
// ============================================================================================
void builtin_help(vector<string> args) {
    (void)args;
    cout << colorize("Mini Language v" + string(MINI_VERSION) + " -- Complete Reference", COLOR_BRIGHT_CYAN) << endl;
    cout << colorize("Author: " + string(MINI_AUTHOR) + " | Copyright: " + string(MINI_COPYRIGHT), COLOR_DIM) << endl;
    cout << endl;

    cout << colorize("BASIC COMMANDS", COLOR_YELLOW) << endl;
    cout << "  Interactive startup clears the terminal before showing the REPL." << endl;
    cout << "  Normal prompt: <current-path> | Developer prompt: MINI-DEV (current-path) >" << endl;
    cout << "  Developer mode clears again and keeps the terminal's own background." << endl;
    cout << "  --nocolor              - Disable console colors (CLI option)" << endl;
    cout << "  --compile file.mini   - Build a standalone executable" << endl;
    cout << "  dev                    - Clear screen and enter restricted developer console" << endl;
    cout << "  devp :;: file.mini :;: - Compile a native plugin with g++ (developer mode)" << endl;
    cout << "  devc :;: name :;:      - Find and compile name.mini (developer mode)" << endl;
    cout << "  --compile file.mini out.exe - Choose executable name" << endl;
    cout << "  print [text|var]       - Print without newline" << endl;
    cout << "  println [text|var]     - Print with newline" << endl;
    cout << "  input [prompt]         - Get user input (auto-detects type)" << endl;
    cout << "  input_int [prompt]     - Get integer input" << endl;
    cout << "  input_str [prompt]     - Get string input" << endl;
    cout << "  input_bool [prompt]    - Get boolean input" << endl;
    cout << "  input_char [prompt]    - Get character input" << endl;
    cout << "  clear                  - Clear screen" << endl;
    cout << "  cd path                - Change current directory" << endl;
    cout << "  pwd                    - Show current directory" << endl;
    cout << "  edit filename          - Open Mini console editor" << endl;
    cout << "  help                   - Show this help" << endl;
    cout << "  version                - Show version info" << endl;
    cout << "  sleep seconds          - Pause for seconds (supports decimals)" << endl;
    cout << "  wait key a             - Wait until a keyboard key is pressed" << endl;
    cout << "  wait mouse right       - Wait until a mouse button is clicked" << endl;
    cout << "  wait mouse_pressed left - Wait until a mouse button is held" << endl;
    cout << "  stop                   - Stop the current Mini program" << endl;
    cout << "  exit / quit            - Exit the program" << endl;
    cout << "  print \"{:red:}hello{:end:}\" - Inline text colors" << endl;
    cout << "  add :;: plugin_name :;: - Load plugins/plugin_name.miniplugin" << endl;
    cout << "  Colors: black red green yellow blue magenta cyan white" << endl;
    cout << "          dark_* / light_* / bright_* plus bold dim underline" << endl;
    cout << endl;

    cout << colorize("VARIABLES & TYPES", COLOR_YELLOW) << endl;
    cout << "  var = value            - Set variable (auto-type)" << endl;
    cout << "  let var = value        - Declare variable" << endl;
    cout << "  const var = value      - Constant variable" << endl;
    cout << "  var += value           - Add to variable" << endl;
    cout << "  var -= value           - Subtract from variable" << endl;
    cout << "  var *= value           - Multiply variable" << endl;
    cout << "  var /= value           - Divide variable" << endl;
    cout << "  var++ / var--          - Increment / Decrement" << endl;
    cout << "  inc var / dec var      - Increment / Decrement by 1" << endl;
    cout << "  delete var             - Delete variable" << endl;
    cout << "  vars                   - List all variables" << endl;
    cout << "  type var / typeof var  - Show variable type" << endl;
    cout << "  clear_vars             - Clear all variables" << endl;
    cout << endl;

    cout << colorize("CONTROL FLOW", COLOR_YELLOW) << endl;
    cout << "  if condition ... endif       - If statement" << endl;
    cout << "  if ... elif ... else ... endif - If-elif-else chain" << endl;
    cout << "  while condition ... endwhile - While loop" << endl;
    cout << "  for var=start to end ... endfor - For loop" << endl;
    cout << "  forstep var=start to end step N ... endfor - For with step" << endl;
    cout << "  repeat N times ... endrepeat - Repeat N times" << endl;
    cout << "  foreach var in arr ... endforeach - Iterate over array" << endl;
    cout << "  break                        - Break out of loop" << endl;
    cout << "  continue                     - Skip to next iteration" << endl;
    cout << "  return [value]               - Return from function" << endl;
    cout << endl;

    cout << colorize("FUNCTIONS", COLOR_YELLOW) << endl;
    cout << "  func name(params) ... endfunc - Define function" << endl;
    cout << "  call name(args)               - Call function" << endl;
    cout << "  x = call name(args)           - Call as expression" << endl;
    cout << "  return value                  - Return value" << endl;
    cout << "  Nested calls supported: call add(call mul(2,3), 10)" << endl;
    cout << endl;

    cout << colorize("STRING FUNCTIONS", COLOR_YELLOW) << endl;
    cout << "  len var                   - Get length of string or array" << endl;
    cout << "  str_len var               - Get string length" << endl;
    cout << "  str_substr var start len  - Get substring" << endl;
    cout << "  str_replace var from to   - Replace substring" << endl;
    cout << "  str_contains var sub      - Check if contains substring" << endl;
    cout << "  str_find var sub          - Find substring position" << endl;
    cout << "  str_trim var              - Remove whitespace" << endl;
    cout << "  str_upper var             - Convert to uppercase" << endl;
    cout << "  str_lower var             - Convert to lowercase" << endl;
    cout << "  str_capitalize var        - Capitalize first letter" << endl;
    cout << "  str_repeat var n          - Repeat string n times" << endl;
    cout << "  str_split var delim       - Split string into array" << endl;
    cout << "  str_join arr delim        - Join array into string" << endl;
    cout << "  str_reverse var           - Reverse a string (v4.0)" << endl;
    cout << "  str_count var sub         - Count occurrences (v4.0)" << endl;
    cout << "  str_index_of var sub      - Find first index (v4.0)" << endl;
    cout << endl;

    cout << colorize("ARRAY FUNCTIONS", COLOR_YELLOW) << endl;
    cout << "  arr = [1, 2, 3]           - Create array" << endl;
    cout << "  arr[0] = value            - Set array element" << endl;
    cout << "  array_push arr value      - Add element to end" << endl;
    cout << "  array_pop arr             - Remove last element" << endl;
    cout << "  array_size arr            - Get array size" << endl;
    cout << "  array_sort arr            - Sort array" << endl;
    cout << "  array_reverse arr         - Reverse array" << endl;
    cout << "  array_contains arr value  - Check if value exists" << endl;
    cout << "  array_clear arr           - Clear array" << endl;
    cout << "  array_at arr index        - Get element at index" << endl;
    cout << "  array_index_of arr val    - Find index of value (v4.0)" << endl;
    cout << "  push arr value            - Shorthand push (v4.0)" << endl;
    cout << "  pop arr                   - Shorthand pop (v4.0)" << endl;
    cout << endl;

    cout << colorize("COLLECTION HIGHER-ORDER (v4.0)", COLOR_YELLOW) << endl;
    cout << "  map arr funcName          - Transform elements -> map_result" << endl;
    cout << "  filter arr funcName       - Filter elements -> filter_result" << endl;
    cout << "  reduce arr func init      - Reduce to single value -> reduce_result" << endl;
    cout << "  foreach_call arr func     - Call function for each element" << endl;
    cout << "  find arr funcName         - Find first match -> find_result" << endl;
    cout << endl;

    cout << colorize("DICTIONARY FUNCTIONS", COLOR_YELLOW) << endl;
    cout << "  dict_set dict key value   - Set a key to a value" << endl;
    cout << "  dict_get dict key         - Get value for a key (-> dict_get)" << endl;
    cout << "  dict_remove dict key      - Remove a key" << endl;
    cout << "  dict_contains dict key    - Check if key exists" << endl;
    cout << "  dict_keys dict            - List all keys" << endl;
    cout << "  dict_size dict            - Number of keys" << endl;
    cout << "  dict_clear dict           - Remove all keys" << endl;
    cout << endl;

    cout << colorize("MATH FUNCTIONS", COLOR_YELLOW) << endl;
    cout << "  sin(x), cos(x), tan(x)           - Trig (radians)" << endl;
    cout << "  sin_deg(x), cos_deg(x), tan_deg(x) - Trig (degrees)" << endl;
    cout << "  sqrt(x), pow(x,y), abs(x)        - Basic math" << endl;
    cout << "  floor(x), ceil(x), round(x)      - Rounding" << endl;
    cout << "  min(a,b), max(a,b), clamp(x,mn,mx) - Bounds" << endl;
    cout << "  gcd(a,b), lcm(a,b)               - Number theory" << endl;
    cout << "  factorial(n), fibonacci(n), is_prime(n)" << endl;
    cout << "  lerp(a,b,t)                      - Linear interpolation" << endl;
    cout << "  log(x), log2(x), log10(x)        - Logarithms (v4.0)" << endl;
    cout << "  sign(x)                           - Sign function (v4.0)" << endl;
    cout << endl;

    cout << colorize("FILE OPERATIONS", COLOR_YELLOW) << endl;
    cout << "  file_read filename         - Read file content" << endl;
    cout << "  file_write filename content - Write file" << endl;
    cout << "  file_append filename content - Append to file" << endl;
    cout << "  file_exists filename       - Check if file exists" << endl;
    cout << "  file_size filename         - Get file size" << endl;
    cout << "  file_delete filename       - Delete file" << endl;
    cout << "  file_copy src dst          - Copy file" << endl;
    cout << "  file_move src dst          - Move file" << endl;
    cout << "  file_list path             - List files in directory" << endl;
    cout << "  file_write / file_append accept quoted text with spaces" << endl;
    cout << endl;

    cout << colorize("SYSTEM & DEBUGGING", COLOR_YELLOW) << endl;
    cout << "  system cmd               - Run system command" << endl;
    cout << "  time                     - Get current date/time" << endl;
    cout << "  clock                    - Get elapsed time (ms)" << endl;
    cout << "  debug on|off             - Enable/disable debug mode" << endl;
    cout << "  trace on|off             - Enable/disable trace mode" << endl;
    cout << "  quiet on|off             - Enable/disable quiet mode" << endl;
    cout << "  warnings on|off          - Enable/disable warnings" << endl;
    cout << "  color_output on|off      - Enable/disable colors" << endl;
    cout << "  sleep ms                 - Sleep for milliseconds" << endl;
    cout << "  beep [freq] [dur]        - Play beep sound" << endl;
    cout << "  gotoxy x y               - Move cursor" << endl;
    cout << "  keyboard \"a\"       - Easy key polling for if/while" << endl;
    cout << "  mouse \"left\"  - Detect mouse click" << endl;
    cout << "  :;: ... :;:            - Multiline Mini block comment" << endl;
    cout << "  md5 str / sha1 str / hash str - Hash functions (v4.0)" << endl;
    cout << "  assert condition [msg]   - Assert condition (v4.0)" << endl;
    cout << endl;

    cout << colorize("EXAMPLES", COLOR_YELLOW) << endl;
    cout << "  println \"Hello, World!\"" << endl;
    cout << "  name = input \"Your name? \"" << endl;
    cout << "  for i = 1 to 10" << endl;
    cout << "    println i" << endl;
    cout << "  endfor" << endl;
    cout << "  func factorial(n)" << endl;
    cout << "    if n <= 1" << endl;
    cout << "      return 1" << endl;
    cout << "    endif" << endl;
    cout << "    return n * call factorial(n - 1)" << endl;
    cout << "  endfunc" << endl;
    cout << endl;

    cout << colorize("PLUGIN DEVELOPMENT (MINI 5.0.0)", COLOR_YELLOW) << endl;
    cout << "  1. Start Mini interactively and type dev to enter the restricted developer console." << endl;
    cout << "  2. Create name.mini with +/mini-dev\\+ ... !cpp! ... ?cpp? ... -/mini+dev\\-." << endl;
    cout << "  3. Use devc :;: name :;: to find name.mini and compile it with g++." << endl;
    cout << "  4. Use devp :;: path/name.mini :;: when you want to specify the source path." << endl;
    cout << "  5. In a normal Mini program, load it with add :;: name :;:." << endl;
    cout << "  6. The compiled file is plugins/name.miniplugin beside the Mini executable." << endl;
    cout << "  7. Put name.minih beside the plugin source; include it in C++ as #include \"name.h\"." << endl;
    cout << "  8. Required export: extern \"C\" MINI_PLUGIN_EXPORT void mini_plugin_init(MiniPluginAPI* api)." << endl;
    cout << "  API: register_command, print, println, get_number, set_number, get_string," << endl;
    cout << "       set_string and report_error. See help.txt / dev then help for the full guide." << endl;
    cout << "  Optional *$open$* copies readable .mini/.minih sources to plugins/source/." << endl;
    cout << "  Required build tool: g++. Linux: sudo apt install g++; macOS: xcode-select --install;" << endl;
    cout << "  Windows: install MinGW-w64. Native plugins are executable code; only load trusted files." << endl;
    cout << endl;
}
