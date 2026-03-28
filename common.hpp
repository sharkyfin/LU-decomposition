#pragma once

typedef unsigned int Size;

constexpr double DEFAULT_EPSILON = 1e-12;

inline double absValue(double value) {
    return value < 0.0 ? -value : value;
}

inline double sqrtValue(double value) {
    if (value <= 0.0) {
        return 0.0;
    }

    double current = value > 1.0 ? value : 1.0;
    for (int iteration = 0; iteration < 60; ++iteration) {
        current = 0.5 * (current + value / current);
    }

    return current;
}
