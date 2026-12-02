#include "graphics.h"

// ============================================================================
//                           GRAPHICS MODULE v4.0.0
// ============================================================================

// ---------------------------------------------------------------------------
//  Screen Control
// ---------------------------------------------------------------------------

void clearScreen() {
#ifdef _WIN32
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (output != INVALID_HANDLE_VALUE && GetConsoleMode(output, &mode)) {
        // cls clears the visible console buffer without printing shell output.
        system("cls");
    }
#else
    // Do not leak terminal escape codes into redirected output (tests, pipes,
    // log files). ANSI clear codes are control sequences, not text colors, so
    // they remain enabled even when --nocolor is selected.
    if (isatty(STDOUT_FILENO)) {
        cout << "\033[3J\033[2J\033[H";
        cout.flush();
    }
#endif
}

void gotoxy(int x, int y) {
#ifdef _WIN32
    COORD coord;
    coord.X = (SHORT)x;
    coord.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
#else
    cout << "\033[" << y + 1 << ";" << x + 1 << "H";
    cout.flush();
#endif
}

void setColor(int color) {
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
#else
    cout << "\033[1;" << (30 + color % 8) << "m";
    cout.flush();
#endif
}

void setBackgroundColor(int bg) {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    WORD currentAttr = csbi.wAttributes;
    WORD newAttr = (currentAttr & 0x0F) | ((WORD)(bg) << 4);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), newAttr);
#else
    cout << "\033[" << (40 + bg) << "m";
    cout.flush();
#endif
}

void setCursorVisible(bool visible) {
#ifdef _WIN32
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = visible ? TRUE : FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
#else
    if (visible) {
        cout << "\033[?25h";
    } else {
        cout << "\033[?25l";
    }
    cout.flush();
#endif
}

void setWindowTitle(const string& title) {
#ifdef _WIN32
    SetConsoleTitleA(title.c_str());
#else
    if (colorOutput) {
        cout << "\033]0;" << title << "\007";
        cout.flush();
    }
#endif
}

// ---------------------------------------------------------------------------
//  Console Dimensions
// ---------------------------------------------------------------------------

int getConsoleWidth() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        return csbi.srWindow.Right - csbi.srWindow.Left + 1;
    }
    return 80;
#else
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
        return ws.ws_col;
    }
    return 80;
#endif
}

int getConsoleHeight() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    }
    return 25;
#else
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
        return ws.ws_row;
    }
    return 25;
#endif
}

// ---------------------------------------------------------------------------
//  Drawing
// ---------------------------------------------------------------------------

void drawBox(int x, int y, int w, int h, const string& title) {
    if (w < 2 || h < 2) return;

    gotoxy(x, y);

    // Top border
    cout << "\xC9"; // ┌
    for (int i = 0; i < w - 2; i++) cout << "\xCD"; // ═
    cout << "\xBB"; // ┐
    cout << endl;

    // Title row (if provided)
    if (!title.empty() && h > 2) {
        gotoxy(x, y + 1);
        cout << "\xBA"; // ║
        int pad = w - 2;
        int tLen = (int)title.length();
        if (tLen > pad - 2) {
            cout << " " << title.substr(0, pad - 2) << " ";
        } else {
            int leftPad = (pad - tLen) / 2;
            int rightPad = pad - tLen - leftPad;
            for (int i = 0; i < leftPad; i++) cout << ' ';
            cout << title;
            for (int i = 0; i < rightPad; i++) cout << ' ';
        }
        cout << "\xBA"; // ║
        cout << endl;
    }

    // Middle rows
    int startRow = title.empty() ? 1 : 2;
    for (int row = startRow; row < h - 1; row++) {
        gotoxy(x, y + row);
        cout << "\xBA"; // ║
        for (int i = 0; i < w - 2; i++) cout << ' ';
        cout << "\xBA"; // ║
        cout << endl;
    }

    // Bottom border
    gotoxy(x, y + h - 1);
    cout << "\xC8"; // ╚
    for (int i = 0; i < w - 2; i++) cout << "\xCD"; // ═
    cout << "\xBC"; // ╝
    cout << endl;
}

void drawLine(int x1, int y1, int x2, int y2, char ch) {
    if (x1 == x2) {
        // Vertical line
        int minY = min(y1, y2);
        int maxY = max(y1, y2);
        for (int y = minY; y <= maxY; y++) {
            gotoxy(x1, y);
            cout << ch;
        }
    } else if (y1 == y2) {
        // Horizontal line
        int minX = min(x1, x2);
        int maxX = max(x1, x2);
        for (int x = minX; x <= maxX; x++) {
            gotoxy(x, y1);
            cout << ch;
        }
    } else {
        // Diagonal line (Bresenham-like)
        int dx = abs(x2 - x1);
        int dy = abs(y2 - y1);
        int sx = (x1 < x2) ? 1 : -1;
        int sy = (y1 < y2) ? 1 : -1;
        int err = dx - dy;

        int cx = x1, cy = y1;
        while (true) {
            gotoxy(cx, cy);
            cout << ch;
            if (cx == x2 && cy == y2) break;
            int e2 = 2 * err;
            if (e2 > -dy) { err -= dy; cx += sx; }
            if (e2 < dx) { err += dx; cy += sy; }
        }
    }
    cout.flush();
}

void drawCircle(int cx, int cy, int r, char ch) {
    // Midpoint circle algorithm
    int x = r, y = 0;
    int d = 1 - r;

    while (x >= y) {
        gotoxy(cx + x, cy + y); cout << ch;
        gotoxy(cx - x, cy + y); cout << ch;
        gotoxy(cx + x, cy - y); cout << ch;
        gotoxy(cx - x, cy - y); cout << ch;
        gotoxy(cx + y, cy + x); cout << ch;
        gotoxy(cx - y, cy + x); cout << ch;
        gotoxy(cx + y, cy - x); cout << ch;
        gotoxy(cx - y, cy - x); cout << ch;

        y++;
        if (d <= 0) {
            d += 2 * y + 1;
        } else {
            x--;
            d += 2 * (y - x) + 1;
        }
    }
    cout.flush();
}

// ---------------------------------------------------------------------------
//  Input
// ---------------------------------------------------------------------------

int getch_noblock() {
#ifdef _WIN32
    if (_kbhit()) {
        return _getch();
    }
    return -1;
#else
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);
    ch = getchar();
    fcntl(STDIN_FILENO, F_SETFL, 0);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}

int getch_block() {
#ifdef _WIN32
    return _getch();
#else
    struct termios oldt, newt;
    int ch;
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
    string line;
    getline(cin, line);
    return line;
}

string getLineWithPrompt(const string& prompt) {
    cout << prompt;
    cout.flush();
    return getLine();
}

int getKeyCode() {
#ifdef _WIN32
    int ch = _getch();
    if (ch == 0 || ch == 224) {
        return _getch() + 256;
    }
    return ch;
#else
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    if (ch == 27) {
        int ch2 = getchar();
        int ch3 = getchar();
        if (ch2 == 91) {
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
            return ch3 + 256;
        }
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return 27;
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}

bool isKeyPressed(int key) {
#ifdef _WIN32
    return (GetAsyncKeyState(key) & 0x8000) != 0;
#else
    return (getch_noblock() == key);
#endif
}

void clearInputBuffer() {
#ifdef _WIN32
    while (_kbhit()) _getch();
#else
    // Flush stdin
    tcflush(STDIN_FILENO, TCIFLUSH);
#endif
}

// ---------------------------------------------------------------------------
//  Sound
// ---------------------------------------------------------------------------

void beep(int frequency, int duration) {
    (void)frequency;
    (void)duration;
#ifdef _WIN32
    Beep(frequency, duration);
#else
    cout << "\a";
    cout.flush();
#endif
}

void playTone(int freq, int duration) {
#ifdef _WIN32
    Beep(freq, duration);
#else
    // Use terminal bell as a simple fallback
    int cycles = (freq * duration) / 1000;
    for (int i = 0; i < min(cycles, 50); i++) {
        cout << "\a";
        usleep(duration * 1000 / max(cycles, 1));
    }
    cout.flush();
#endif
}

void playNote(char note, int octave, int duration) {
    // Note frequency table (A4 = 440 Hz)
    static const double noteFreqs[] = {
        261.63, 293.66, 329.63, 349.23, 392.00, 440.00, 493.88
    };
    static const string noteNames = "CDEFGAB";

    size_t idx = noteNames.find(toupper((unsigned char)note));
    if (idx == string::npos) return;

    double baseFreq = noteFreqs[idx];
    // Adjust for octave (A4 = index 5, octave 4)
    double adjustedFreq = baseFreq * pow(2.0, octave - 4);

    playTone((int)adjustedFreq, duration);
}
