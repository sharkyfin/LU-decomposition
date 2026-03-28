#pragma once

#include "common.hpp"
#include "matrix.hpp"
#include "vector.hpp"

#include <ctime>
#include <iostream>
#include <random>
#include <string>

template <class Func>
double measureExecutionTime(Func func) {
    const std::clock_t start = std::clock();
    func();
    const std::clock_t finish = std::clock();
    return 1000.0 * static_cast<double>(finish - start) / CLOCKS_PER_SEC;
}

inline Matrix randomMatrix(Size n, unsigned int seed) {
    Matrix matrix(n, n);
    std::mt19937 generator(seed);
    std::uniform_real_distribution<double> distribution(-1.0, 1.0);

    for (Size i = 0; i < n; ++i) {
        for (Size j = 0; j < n; ++j) {
            matrix(i, j) = distribution(generator);
        }
    }

    return matrix;
}

inline Vector randomVector(Size n, unsigned int seed) {
    Vector vector(n);
    std::mt19937 generator(seed);
    std::uniform_real_distribution<double> distribution(-1.0, 1.0);

    for (Size i = 0; i < n; ++i) {
        vector[i] = distribution(generator);
    }

    return vector;
}

inline Matrix hilbertMatrix(Size n) {
    Matrix matrix(n, n);
    for (Size i = 0; i < n; ++i) {
        for (Size j = 0; j < n; ++j) {
            matrix(i, j) = 1.0 / (i + j + 1);
        }
    }
    return matrix;
}

inline Vector multiply(const Matrix& A, const Vector& x) {
    if (A.cols() != x.size()) {
        throw "Несовместимые размеры Matrix и Vector";
    }

    Vector result(A.rows(), 0.0);
    for (Size i = 0; i < A.rows(); ++i) {
        double sum = 0.0;
        for (Size j = 0; j < A.cols(); ++j) {
            sum += A(i, j) * x[j];
        }
        result[i] = sum;
    }

    return result;
}

inline Matrix multiply(const Matrix& A, const Matrix& B) {
    if (A.cols() != B.rows()) {
        throw "Несовместимые размеры матриц";
    }

    Matrix result(A.rows(), B.cols(), 0.0);
    for (Size i = 0; i < A.rows(); ++i) {
        for (Size k = 0; k < A.cols(); ++k) {
            const double value = A(i, k);
            for (Size j = 0; j < B.cols(); ++j) {
                result(i, j) += value * B(k, j);
            }
        }
    }

    return result;
}

inline double residualNorm(const Matrix& A, const Vector& x, const Vector& b) {
    if (A.rows() != b.size()) {
        throw "Несовместимые размеры для вычисления невязки";
    }

    Vector residual = multiply(A, x);
    for (Size i = 0; i < residual.size(); ++i) {
        residual[i] -= b[i];
    }

    return residual.l2Norm();
}

inline double relativeErrorNorm(const Vector& x_approx, const Vector& x_exact) {
    if (x_approx.size() != x_exact.size()) {
        throw "Несовместимые размеры векторов";
    }

    Vector difference(x_exact.size(), 0.0);
    for (Size i = 0; i < x_exact.size(); ++i) {
        difference[i] = x_approx[i] - x_exact[i];
    }

    const double exact_norm = x_exact.l2Norm();
    if (exact_norm <= DEFAULT_EPSILON) {
        return difference.l2Norm();
    }

    return difference.l2Norm() / exact_norm;
}

inline double matrixMaxAbsDifference(const Matrix& A, const Matrix& B) {
    if (A.rows() != B.rows() || A.cols() != B.cols()) {
        throw "Несовместимые размеры матриц";
    }

    double maximum = 0.0;
    for (Size i = 0; i < A.rows(); ++i) {
        for (Size j = 0; j < A.cols(); ++j) {
            const double difference = absValue(A(i, j) - B(i, j));
            if (difference > maximum) {
                maximum = difference;
            }
        }
    }

    return maximum;
}

inline void printSeparator(Size width = 96, char symbol = '-') {
    for (Size i = 0; i < width; ++i) {
        std::cout << symbol;
    }
    std::cout << '\n';
}

inline void printSectionHeader(const std::string& title) {
    std::cout << '\n' << title << '\n';
    const Size title_width = static_cast<Size>(title.size());
    printSeparator(title_width > 96 ? title_width : 96);
}
