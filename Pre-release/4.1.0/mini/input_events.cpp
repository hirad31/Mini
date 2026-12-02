#include "input_events.h"
#include "utilities.h"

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
    string k = normalizeKeyName(key);
    if (k.size() == 1) return false;
    return false;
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
