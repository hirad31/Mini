#pragma once
#include "common.h"

// String utilities
string trim(const string& s);
string trimLeft(const string& s);
string trimRight(const string& s);
string stripComments(const string& s);
string toLower(const string& s);
string toUpper(const string& s);
string capitalize(const string& s);
bool startsWith(const string& s, const string& prefix);
bool endsWith(const string& s, const string& suffix);
bool contains(const string& s, const string& sub);
string replaceAll(const string& s, const string& from, const string& to);
string replaceFirst(const string& s, const string& from, const string& to);
string replaceLast(const string& s, const string& from, const string& to);
string substring(const string& s, int start, int length = -1);
vector<string> split(const string& s, char delim);
vector<string> splitPrintArgs(const string& s);
vector<string> splitString(const string& s, const string& delim);
string join(const vector<string>& v, const string& delim);
string joinString(const vector<string>& v, char delim);
string repeat(const string& s, int count);
string padLeft(const string& s, int width, char pad = ' ');
string padRight(const string& s, int width, char pad = ' ');
string padCenter(const string& s, int width, char pad = ' ');
string escapeString(const string& s);
string unescapeString(const string& s);
vector<string> splitArgsTopLevel(const string& s);
vector<string> splitWhitespaceArgs(const string& s);
void normalizeProgramComments(vector<string>& lines);

// Type checks
bool isNumber(const string& s);
bool isInteger(const string& s);
bool isBoolean(const string& s);
bool isAlpha(const string& s);
bool isAlnum(const string& s);
bool isValidIdentifier(const string& s);

// Parsers
int parseInt(const string& s);
double parseDouble(const string& s);
long long parseLong(const string& s);

// Hash functions
unsigned long hashDJB2(const string& s);
unsigned long hashSDBM(const string& s);
unsigned long hashMurmur(const string& s);
string md5Hash(const string& s);
string sha1Hash(const string& s);

// Time functions
string getCurrentDateTime();
string getCurrentDate();
string getCurrentTime();
string getCurrentTimeISO();
long long getTimestamp();
long long getTimestampMicro();
long long getTimestampNano();
string formatDuration(long long ms);
void sleepMillis(int ms);
void sleepMicros(int us);
void sleepSeconds(double seconds);
string renderColorTags(const string& text);

// Color constants
extern const string COLOR_RESET;
extern const string COLOR_BOLD;
extern const string COLOR_DIM;
extern const string COLOR_ITALIC;
extern const string COLOR_UNDERLINE;
extern const string COLOR_BLACK;
extern const string COLOR_RED;
extern const string COLOR_GREEN;
extern const string COLOR_YELLOW;
extern const string COLOR_BLUE;
extern const string COLOR_MAGENTA;
extern const string COLOR_CYAN;
extern const string COLOR_WHITE;
extern const string COLOR_BRIGHT_BLACK;
extern const string COLOR_BRIGHT_RED;
extern const string COLOR_BRIGHT_GREEN;
extern const string COLOR_BRIGHT_YELLOW;
extern const string COLOR_BRIGHT_BLUE;
extern const string COLOR_BRIGHT_MAGENTA;
extern const string COLOR_BRIGHT_CYAN;
extern const string COLOR_BRIGHT_WHITE;
extern const string BG_BLACK;
extern const string BG_RED;
extern const string BG_GREEN;
extern const string BG_YELLOW;
extern const string BG_BLUE;
extern const string BG_MAGENTA;
extern const string BG_CYAN;
extern const string BG_WHITE;

// Color output functions
string colorize(const string& text, const string& color);
string colorizeRed(const string& s);
string colorizeGreen(const string& s);
string colorizeYellow(const string& s);
string colorizeBlue(const string& s);
string colorizeMagenta(const string& s);
string colorizeCyan(const string& s);
string colorizeWhite(const string& s);
string colorizeBrightRed(const string& s);
string colorizeBrightGreen(const string& s);
string colorizeBrightYellow(const string& s);
string colorizeBrightBlue(const string& s);
void printColored(const string& s, const string& color);
