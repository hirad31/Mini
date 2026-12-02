#pragma once
#include "common.h"
#include "utilities.h"

// ============================================================================
//                           MATH EXTRA MODULE v4.0.0
// ============================================================================

// --- Number Theory ---
long long factorial(int n);
long long fibonacci(int n);
bool isPrime(long long n);
vector<long long> primeFactors(long long n);

// --- GCD / LCM ---
long long gcd(long long a, long long b);
long long lcm(long long a, long long b);

// --- Digit Operations ---
int digitSum(long long n);
int digitCount(long long n);

// --- Palindrome Checks ---
bool isPalindrome(const string& s);
bool isPalindromeNumber(long long n);

// --- Interpolation & Clamping ---
double lerp(double a, double b, double t);
double clamp(double x, double lo, double hi);
int clampInt(int x, int lo, int hi);
double mapRange(double x, double inMin, double inMax, double outMin, double outMax);

// --- Angle Conversion ---
double degToRad(double deg);
double radToDeg(double rad);

// --- Trig in Degrees ---
double sinDeg(double deg);
double cosDeg(double deg);
double tanDeg(double deg);

// --- Logarithms (NEW v4.0.0) ---
double logBase(double x, double base);
double log2Custom(double x);
double log10Custom(double x);

// --- Sign (NEW v4.0.0) ---
int sign(double x);
