#include "random_extra.h"

// ============================================================================
//                        RANDOM EXTRA MODULE v4.0.0
// ============================================================================

static mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void seedRandom() {
    static bool seeded = false;
    if (!seeded) {
        rng.seed(chrono::steady_clock::now().time_since_epoch().count());
        seeded = true;
    }
}

int randomInt(int min, int max) {
    uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

double randomDouble(double min, double max) {
    uniform_real_distribution<double> dist(min, max);
    return dist(rng);
}

bool randomBool() {
    uniform_int_distribution<int> dist(0, 1);
    return dist(rng) == 1;
}

string randomString(int length) {
    static const string chars =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789";
    uniform_int_distribution<int> dist(0, (int)chars.size() - 1);

    string result;
    result.reserve(length);
    for (int i = 0; i < length; i++) {
        result += chars[dist(rng)];
    }
    return result;
}
