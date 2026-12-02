#include "math_extra.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ============================================================================
//                           MATH EXTRA MODULE v4.0.0
// ============================================================================

// ---------------------------------------------------------------------------
//  Number Theory
// ---------------------------------------------------------------------------

long long factorial(int n) {
    if (n < 0) return -1;
    if (n <= 1) return 1;
    long long result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

long long fibonacci(int n) {
    if (n < 0) return -1;
    if (n == 0) return 0;
    if (n == 1) return 1;
    long long a = 0, b = 1;
    for (int i = 2; i <= n; i++) {
        long long temp = a + b;
        a = b;
        b = temp;
    }
    return b;
}

bool isPrime(long long n) {
    if (n < 2) return false;
    if (n < 4) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

vector<long long> primeFactors(long long n) {
    vector<long long> factors;
    if (n <= 1) return factors;

    // Factor out 2
    while (n % 2 == 0) {
        factors.push_back(2);
        n /= 2;
    }

    // Factor out odd numbers starting from 3
    for (long long i = 3; i * i <= n; i += 2) {
        while (n % i == 0) {
            factors.push_back(i);
            n /= i;
        }
    }

    // If n is still greater than 1, it is a prime factor
    if (n > 1) {
        factors.push_back(n);
    }

    return factors;
}

// ---------------------------------------------------------------------------
//  GCD / LCM
// ---------------------------------------------------------------------------

long long gcd(long long a, long long b) {
    a = a < 0 ? -a : a;
    b = b < 0 ? -b : b;
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

long long lcm(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    a = a < 0 ? -a : a;
    b = b < 0 ? -b : b;
    return (a / gcd(a, b)) * b;
}

// ---------------------------------------------------------------------------
//  Digit Operations
// ---------------------------------------------------------------------------

int digitSum(long long n) {
    if (n < 0) n = -n;
    int sum = 0;
    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }
    return sum;
}

int digitCount(long long n) {
    if (n == 0) return 1;
    if (n < 0) n = -n;
    int count = 0;
    while (n > 0) {
        count++;
        n /= 10;
    }
    return count;
}

// ---------------------------------------------------------------------------
//  Palindrome Checks
// ---------------------------------------------------------------------------

bool isPalindrome(const string& s) {
    string clean;
    for (char c : s) {
        if (isalnum((unsigned char)c)) {
            clean += tolower((unsigned char)c);
        }
    }
    if (clean.empty()) return true;
    int left = 0;
    int right = (int)clean.size() - 1;
    while (left < right) {
        if (clean[left] != clean[right]) return false;
        left++;
        right--;
    }
    return true;
}

bool isPalindromeNumber(long long n) {
    if (n < 0) return false;
    if (n < 10) return true;

    long long reversed = 0;
    long long original = n;
    while (n > 0) {
        reversed = reversed * 10 + n % 10;
        n /= 10;
    }
    return original == reversed;
}

// ---------------------------------------------------------------------------
//  Interpolation & Clamping
// ---------------------------------------------------------------------------

double lerp(double a, double b, double t) {
    return a + (b - a) * t;
}

double clamp(double x, double lo, double hi) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

int clampInt(int x, int lo, int hi) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

double mapRange(double x, double inMin, double inMax, double outMin, double outMax) {
    if (inMax == inMin) return outMin;
    return outMin + (x - inMin) * (outMax - outMin) / (inMax - inMin);
}

// ---------------------------------------------------------------------------
//  Angle Conversion
// ---------------------------------------------------------------------------

double degToRad(double deg) {
    return deg * M_PI / 180.0;
}

double radToDeg(double rad) {
    return rad * 180.0 / M_PI;
}

// ---------------------------------------------------------------------------
//  Trig in Degrees
// ---------------------------------------------------------------------------

double sinDeg(double deg) {
    return sin(degToRad(deg));
}

double cosDeg(double deg) {
    return cos(degToRad(deg));
}

double tanDeg(double deg) {
    return tan(degToRad(deg));
}

// ---------------------------------------------------------------------------
//  Logarithms (NEW v4.0.0)
// ---------------------------------------------------------------------------

double logBase(double x, double base) {
    if (x <= 0 || base <= 0 || base == 1.0) return NAN;
    return log(x) / log(base);
}

double log2Custom(double x) {
    if (x <= 0) return NAN;
    return log2(x);
}

double log10Custom(double x) {
    if (x <= 0) return NAN;
    return log10(x);
}

// ---------------------------------------------------------------------------
//  Sign (NEW v4.0.0)
// ---------------------------------------------------------------------------

int sign(double x) {
    if (x > 0) return 1;
    if (x < 0) return -1;
    return 0;
}
