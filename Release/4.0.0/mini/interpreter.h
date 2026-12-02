#pragma once
#include "common.h"
#include "utilities.h"

// Core execution functions
double evaluateExpression(string expr);
bool evaluateCondition(const string& expr);
void executeLine(const string& line);
void executeBlock(int start, int end);
void runProgram();

// Control flow helpers
int findMatchingEnd(int startLine, const string& startKeyword, const string& endKeyword);
