#include "utilities.h"

// Color constants definition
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

// String utilities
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

string substring(const string& s, int start, int length) {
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

string padLeft(const string& s, int width, char pad) {
    if ((int)s.length() >= width) return s;
    return string(width - s.length(), pad) + s;
}

string padRight(const string& s, int width, char pad) {
    if ((int)s.length() >= width) return s;
    return s + string(width - s.length(), pad);
}

string padCenter(const string& s, int width, char pad) {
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

// Type checks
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
    try { return stoi(s); } catch (...) { return 0; }
}

double parseDouble(const string& s) {
    try { return stod(s); } catch (...) { return 0.0; }
}

long long parseLong(const string& s) {
    try { return stoll(s); } catch (...) { return 0; }
}

// Hash functions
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

// Time functions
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

// Color output functions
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
