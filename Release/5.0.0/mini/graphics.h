#pragma once
#include "common.h"

// Screen Control
void clearScreen();
void gotoxy(int x, int y);
void setColor(int color);
void setBackgroundColor(int color);
void setCursorVisible(bool visible);
void setWindowTitle(const string& title);

// Console Dimensions
int getConsoleWidth();
int getConsoleHeight();

// Drawing
void drawBox(int x, int y, int w, int h);
void drawLine(int x1, int y1, int x2, int y2);
void drawCircle(int cx, int cy, int r);

// Input
int getch_noblock();
int getch_block();
string getLine();
string getLineWithPrompt(const string& prompt);
int getKeyCode();
bool isKeyPressed();
void clearInputBuffer();

// Sound
void beep(int frequency, int duration);
void playTone(int frequency, int duration);
void playNote(int note, int octave, int duration);
