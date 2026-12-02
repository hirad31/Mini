#include "input_events.h"
#include "utilities.h"
#include "graphics.h"

#ifdef _WIN32
static bool previousLeft = false;
static bool previousRight = false;
static bool previousMiddle = false;
static int lastMouseX = 0;
static int lastMouseY = 0;
static bool clickedLeft = false;
static bool clickedRight = false;
static bool clickedMiddle = false;

static WORD keyNameToVk(const string& raw) {
    string key = toLower(trim(raw));
    if (key.size() == 1) {
        unsigned char c = (unsigned char)toupper(key[0]);
        if (c >= 'A' && c <= 'Z') return c;
        if (c >= '0' && c <= '9') return c;
    }
    if (key == "space") return VK_SPACE;
    if (key == "enter" || key == "return") return VK_RETURN;
    if (key == "tab") return VK_TAB;
    if (key == "escape" || key == "esc") return VK_ESCAPE;
    if (key == "backspace") return VK_BACK;
    if (key == "shift") return VK_SHIFT;
    if (key == "ctrl" || key == "control") return VK_CONTROL;
    if (key == "alt") return VK_MENU;
    if (key == "left") return VK_LEFT;
    if (key == "right") return VK_RIGHT;
    if (key == "up") return VK_UP;
    if (key == "down") return VK_DOWN;
    if (key == "home") return VK_HOME;
    if (key == "end") return VK_END;
    if (key == "insert") return VK_INSERT;
    if (key == "delete" || key == "del") return VK_DELETE;
    if (key.size() == 2 && key[0] == 'f' && key[1] >= '1' && key[1] <= '9') return (WORD)(VK_F1 + (key[1] - '1'));
    if (key == "f10") return VK_F10;
    if (key == "f11") return VK_F11;
    if (key == "f12") return VK_F12;
    return 0;
}
#endif

string normalizeKeyName(const string& key) {
    string k = toLower(trim(key));
    if (k == "return") return "enter";
    if (k == "esc") return "escape";
    if (k == "control") return "ctrl";
    return k;
}

static bool keyCodeMatches(int code, const string& rawTarget) {
    string target = normalizeKeyName(rawTarget);
    if (target.size() == 1) return tolower((unsigned char)code) == tolower((unsigned char)target[0]);
    if (target == "space") return code == ' ';
    if (target == "enter") return code == '\n' || code == '\r';
    if (target == "tab") return code == '\t';
    if (target == "escape") return code == 27;
    if (target == "backspace") return code == 8 || code == 127;
    if (target == "delete") return code == 127;
    return false;
}

bool miniWaitForKey(const string& key) {
    const string target = normalizeKeyName(key);
    if (target.empty()) return false;
#ifdef _WIN32
    while (!g_stopFlag) {
        if (miniKeyDown(target)) return true;
        sleepMillis(5);
    }
#else
    while (!g_stopFlag) {
        int code = getch_block();
        if (keyCodeMatches(code, target)) return true;
    }
#endif
    return false;
}

void updateInputEvents() {
#ifdef _WIN32
    POINT p;
    if (GetCursorPos(&p)) {
        HWND consoleWindow = GetConsoleWindow();
        if (consoleWindow) {
            RECT r;
            if (GetWindowRect(consoleWindow, &r)) {
                lastMouseX = p.x - r.left;
                lastMouseY = p.y - r.top;
            }
        }
    }
    bool left = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    bool right = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
    bool middle = (GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0;
    clickedLeft = left && !previousLeft;
    clickedRight = right && !previousRight;
    clickedMiddle = middle && !previousMiddle;
    intVars["mouse_x"] = lastMouseX;
    intVars["mouse_y"] = lastMouseY;
    intVars["mouse_pressed"] = (left || right || middle) ? 1 : 0;
    boolVars["mouse_pressed"] = left || right || middle;
    strVars["mouse_button"] = right ? "right" : (left ? "left" : (middle ? "middle" : "none"));
    previousLeft = left;
    previousRight = right;
    previousMiddle = middle;
#endif
}

bool miniKeyDown(const string& key) {
#ifdef _WIN32
    WORD vk = keyNameToVk(key);
    if (!vk) return false;
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
#else
    if (!isatty(STDIN_FILENO)) return false;
    struct termios oldState, rawState;
    if (tcgetattr(STDIN_FILENO, &oldState) != 0) return false;
    rawState = oldState;
    rawState.c_lflag &= (tcflag_t)~(ICANON | ECHO);
    rawState.c_cc[VMIN] = 0;
    rawState.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &rawState) != 0) return false;

    fd_set readSet;
    FD_ZERO(&readSet);
    FD_SET(STDIN_FILENO, &readSet);
    timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;
    bool pressed = false;
    if (select(STDIN_FILENO + 1, &readSet, NULL, NULL, &timeout) > 0) {
        unsigned char ch = 0;
        if (read(STDIN_FILENO, &ch, 1) == 1) pressed = keyCodeMatches((int)ch, key);
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldState);
    return pressed;
#endif
}

bool miniMouseDown(const string& button) {
#ifdef _WIN32
    string b = toLower(trim(button));
    int vk = 0;
    if (b == "left") vk = VK_LBUTTON;
    else if (b == "right") vk = VK_RBUTTON;
    else if (b == "middle") vk = VK_MBUTTON;
    if (!vk) return false;
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
#else
    (void)button;
    return false;
#endif
}

bool miniMouseClicked(const string& button) {
#ifdef _WIN32
    string b = toLower(trim(button));
    if (b == "left") return clickedLeft;
    if (b == "right") return clickedRight;
    if (b == "middle") return clickedMiddle;
    return false;
#else
    (void)button;
    return false;
#endif
}
