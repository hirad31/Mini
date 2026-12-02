#include "editor.h"
#include "utilities.h"
#include "filesystem_ops.h"
#include "graphics.h"

#ifdef _WIN32
static string utf8FromWide(const wstring& ws) {
    if (ws.empty()) return string();
    int size = WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), (int)ws.size(), NULL, 0, NULL, NULL);
    string out(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), (int)ws.size(), &out[0], size, NULL, NULL);
    return out;
}

static wstring wideFromUtf8(const string& s) {
    if (s.empty()) return wstring();
    int size = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), NULL, 0);
    wstring out(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &out[0], size);
    return out;
}

struct EditPos {
    int line;
    int col;
};

static bool lessPos(const EditPos& a, const EditPos& b) {
    return a.line < b.line || (a.line == b.line && a.col < b.col);
}

static EditPos minPos(EditPos a, EditPos b) { return lessPos(a, b) ? a : b; }
static EditPos maxPos(EditPos a, EditPos b) { return lessPos(a, b) ? b : a; }

static string selectionText(const vector<string>& lines, EditPos a, EditPos b) {
    a = minPos(a, b); b = maxPos(a, b);
    if (a.line == b.line) return lines[a.line].substr(a.col, b.col - a.col);
    string out = lines[a.line].substr(a.col) + "\r\n";
    for (int i = a.line + 1; i < b.line; ++i) out += lines[i] + "\r\n";
    out += lines[b.line].substr(0, b.col);
    return out;
}

static void setClipboardUtf8(const string& text) {
    if (!OpenClipboard(NULL)) return;
    EmptyClipboard();
    wstring w = wideFromUtf8(text);
    size_t bytes = (w.size() + 1) * sizeof(wchar_t);
    HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (h) {
        wchar_t* ptr = (wchar_t*)GlobalLock(h);
        memcpy(ptr, w.c_str(), bytes);
        GlobalUnlock(h);
        SetClipboardData(CF_UNICODETEXT, h);
    }
    CloseClipboard();
}

static string getClipboardUtf8() {
    string out;
    if (!OpenClipboard(NULL)) return out;
    HANDLE h = GetClipboardData(CF_UNICODETEXT);
    if (h) {
        wchar_t* ptr = (wchar_t*)GlobalLock(h);
        if (ptr) {
            out = utf8FromWide(ptr);
            GlobalUnlock(h);
        }
    }
    CloseClipboard();
    return out;
}

static void eraseSelection(vector<string>& lines, EditPos& cursor, EditPos a, EditPos b) {
    a = minPos(a, b); b = maxPos(a, b);
    if (a.line == b.line) {
        lines[a.line].erase((size_t)a.col, (size_t)(b.col - a.col));
        cursor = a;
        return;
    }
    string merged = lines[a.line].substr(0, a.col) + lines[b.line].substr(b.col);
    lines[a.line] = merged;
    lines.erase(lines.begin() + a.line + 1, lines.begin() + b.line + 1);
    cursor = a;
}

static void insertText(vector<string>& lines, EditPos& cursor, const string& text) {
    if (text.empty()) return;
    vector<string> parts;
    string cur;
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] == '\r') continue;
        if (text[i] == '\n') { parts.push_back(cur); cur.clear(); }
        else cur += text[i];
    }
    parts.push_back(cur);
    lines[cursor.line].insert((size_t)cursor.col, parts[0]);
    cursor.col += (int)parts[0].size();
    for (size_t i = 1; i < parts.size(); ++i) {
        string tail = lines[cursor.line].substr(cursor.col);
        lines[cursor.line].erase((size_t)cursor.col);
        lines.insert(lines.begin() + cursor.line + 1, parts[i] + tail);
        cursor.line++;
        cursor.col = (int)parts[i].size();
    }
}

static void renderEditor(const vector<string>& lines, EditPos cursor, bool hasSelection, EditPos anchor, int topRow, int left, int width, int height) {
    gotoxy(0, 0);
    cout << colorize("Mini Editor  |  Ctrl+S save  |  Ctrl+C copy  |  Ctrl+V paste  |  Ctrl+Q exit", COLOR_BRIGHT_CYAN);
    string title = "  [" + currentFileName + "]  ";
    cout << title;
    int usable = max(1, height - 2);
    for (int row = 0; row < usable; ++row) {
        int idx = topRow + row;
        gotoxy(0, row + 1);
        string num = to_string(idx + 1);
        num = padLeft(num, 5, ' ');
        cout << num << " ";
        string line = idx < (int)lines.size() ? lines[idx] : "";
        if ((int)line.size() > width) line = line.substr(0, width);
        cout << line;
        int remain = width - (int)line.size();
        if (remain > 0) cout << string(remain, ' ');
    }
    gotoxy(0, height - 1);
    cout << "Line " << (cursor.line + 1) << ", Col " << (cursor.col + 1)
         << (hasSelection ? "  [SELECTING]" : "") << string(max(0, width - 28), ' ');

    int screenX = 6 + cursor.col;
    int screenY = 1 + (cursor.line - topRow);
    if (screenY >= 1 && screenY < height - 1) gotoxy(screenX, screenY);
}

bool editFileInConsole(const string& path) {
    vector<string> lines;
    if (fileExists(path)) {
        ifstream f(path.c_str(), ios::binary);
        string line;
        while (getline(f, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            lines.push_back(line);
        }
        f.close();
    }
    if (lines.empty()) lines.push_back("");
    currentFileName = path;

    HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD oldMode = 0;
    GetConsoleMode(input, &oldMode);
    DWORD mode = ENABLE_EXTENDED_FLAGS | ENABLE_WINDOW_INPUT | ENABLE_MOUSE_INPUT;
    SetConsoleMode(input, mode);

    CONSOLE_CURSOR_INFO oldCursor;
    GetConsoleCursorInfo(output, &oldCursor);
    CONSOLE_CURSOR_INFO editorCursor = oldCursor;
    editorCursor.bVisible = TRUE;
    SetConsoleCursorInfo(output, &editorCursor);

    EditPos cursor = {0, 0};
    EditPos anchor = cursor;
    bool selecting = false;
    bool dirty = false;
    int topRow = 0;
    int width = max(20, getConsoleWidth() - 7);
    int height = max(10, getConsoleHeight());

    auto makeNewLine = [&]() {
        string tail = lines[cursor.line].substr(cursor.col);
        lines[cursor.line].erase(cursor.col);
        lines.insert(lines.begin() + cursor.line + 1, tail);
        cursor.line++; cursor.col = 0; dirty = true;
    };

    clearScreen();
    while (true) {
        if (cursor.line < topRow) topRow = cursor.line;
        if (cursor.line >= topRow + height - 2) topRow = cursor.line - height + 3;
        renderEditor(lines, cursor, selecting, anchor, topRow, 0, width, height);
        INPUT_RECORD rec;
        DWORD read = 0;
        if (!ReadConsoleInputA(input, &rec, 1, &read)) break;
        if (rec.EventType != KEY_EVENT || !rec.Event.KeyEvent.bKeyDown) continue;

        KEY_EVENT_RECORD& k = rec.Event.KeyEvent;
        bool ctrl = (k.dwControlKeyState & (LEFT_CTRL_PRESSED | RIGHT_CTRL_PRESSED)) != 0;
        bool shift = (k.dwControlKeyState & SHIFT_PRESSED) != 0;
        WORD vk = k.wVirtualKeyCode;

        if (ctrl && vk == 'S') {
            ofstream f(path.c_str(), ios::binary);
            for (size_t i = 0; i < lines.size(); ++i) {
                if (i) f << "\r\n";
                f << lines[i];
            }
            f.close();
            dirty = false;
            continue;
        }
        if (ctrl && vk == 'Q') break;
        if (ctrl && vk == 'C') {
            if (selecting && (anchor.line != cursor.line || anchor.col != cursor.col)) {
                setClipboardUtf8(selectionText(lines, anchor, cursor));
            }
            continue;
        }
        if (ctrl && vk == 'V') {
            if (selecting) {
                eraseSelection(lines, cursor, anchor, cursor);
                selecting = false;
            }
            insertText(lines, cursor, getClipboardUtf8());
            dirty = true;
            continue;
        }

        EditPos before = cursor;
        if (vk == VK_LEFT) {
            if (cursor.col > 0) cursor.col--;
            else if (cursor.line > 0) { cursor.line--; cursor.col = (int)lines[cursor.line].size(); }
        } else if (vk == VK_RIGHT) {
            if (cursor.col < (int)lines[cursor.line].size()) cursor.col++;
            else if (cursor.line + 1 < (int)lines.size()) { cursor.line++; cursor.col = 0; }
        } else if (vk == VK_UP) {
            if (cursor.line > 0) { cursor.line--; cursor.col = min(cursor.col, (int)lines[cursor.line].size()); }
        } else if (vk == VK_DOWN) {
            if (cursor.line + 1 < (int)lines.size()) { cursor.line++; cursor.col = min(cursor.col, (int)lines[cursor.line].size()); }
        } else if (vk == VK_HOME) cursor.col = 0;
        else if (vk == VK_END) cursor.col = (int)lines[cursor.line].size();
        else if (vk == VK_BACK) {
            if (selecting) { eraseSelection(lines, cursor, anchor, cursor); selecting = false; }
            else if (cursor.col > 0) { lines[cursor.line].erase((size_t)cursor.col - 1, 1); cursor.col--; dirty = true; }
            else if (cursor.line > 0) { int old = cursor.line; cursor.line--; cursor.col = (int)lines[cursor.line].size(); lines[cursor.line] += lines[old]; lines.erase(lines.begin() + old); dirty = true; }
        } else if (vk == VK_DELETE) {
            if (selecting) { eraseSelection(lines, cursor, anchor, cursor); selecting = false; }
            else if (cursor.col < (int)lines[cursor.line].size()) { lines[cursor.line].erase(cursor.col, 1); dirty = true; }
            else if (cursor.line + 1 < (int)lines.size()) { lines[cursor.line] += lines[cursor.line + 1]; lines.erase(lines.begin() + cursor.line + 1); dirty = true; }
        } else if (vk == VK_RETURN) {
            makeNewLine();
        } else if (k.uChar.AsciiChar >= 32) {
            if (selecting) { eraseSelection(lines, cursor, anchor, cursor); selecting = false; }
            lines[cursor.line].insert((size_t)cursor.col, 1, k.uChar.AsciiChar);
            cursor.col++;
            dirty = true;
        }

        bool navigation = (vk == VK_LEFT || vk == VK_RIGHT || vk == VK_UP || vk == VK_DOWN || vk == VK_HOME || vk == VK_END);
        if (shift && navigation) {
            if (!selecting) { anchor = before; selecting = true; }
        } else if (!shift && vk != VK_RETURN) {
            selecting = false;
        }
    }

    SetConsoleMode(input, oldMode);
    SetConsoleCursorInfo(output, &oldCursor);
    clearScreen();
    cout << colorize(MINI_VERSION_FULL, COLOR_BRIGHT_CYAN) << endl;
    return true;
}
#else
bool editFileInConsole(const string& path) {
    cout << "Mini editor on this terminal uses line mode. Type lines; enter an empty line to save.\n";
    vector<string> lines;
    if (fileExists(path)) {
        ifstream f(path.c_str()); string line;
        while (getline(f, line)) lines.push_back(line);
    }
    if (!lines.empty()) {
        for (size_t i = 0; i < lines.size(); ++i) cout << to_string(i + 1) << ": " << lines[i] << '\n';
        cout << "--- append/edit below ---\n";
    }
    string line;
    while (getline(cin, line)) {
        if (line.empty()) break;
        lines.push_back(line);
    }
    ofstream f(path.c_str());
    for (size_t i = 0; i < lines.size(); ++i) { if (i) f << '\n'; f << lines[i]; }
    f.close();
    return true;
}
#endif
