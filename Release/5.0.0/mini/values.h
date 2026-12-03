#pragma once
#include "common.h"
#include "utilities.h"

// Initialize all system variables and global state
void initSystemVariables();

// Variable access
string getValueAsString(const string& arg);
void setVariable(const string& var, const string& value);

// Expression evaluation
double evalExprForPrint(string tok);
bool looksLikeComparisonExpr(const string& tok);
bool looksLikeArithmeticExpr(const string& tok);

// Call expressions
bool isCallExpr(const string& tok);
string substituteCallExprs(const string& expr);
string evalArgToken(const string& tok);
string evalCallExpr(const string& callTok);
