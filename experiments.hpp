#pragma once

#include "gauss.hpp"
#include "utils.hpp"

#include <iomanip>
#include <iostream>

inline void requireSmallValue(double value, double threshold,
                              const char* message) {
    if (value > threshold) {
        throw message;
    }
}

inline Vector createKnownSolution() {
    Vector x(3, 0.0);
    x[0] = 3.0;
    x[1] = 1.0;
    x[2] = 2.0;
    return x;
}

inline Matrix createSelfCheckMatrix() {
    Matrix A(3, 3, 0.0);
    A(0, 0) = 3.0;
    A(0, 1) = 2.0;
    A(0, 2) = -4.0;
    A(1, 0) = 2.0;
    A(1, 1) = 3.0;
    A(1, 2) = 3.0;
    A(2, 0) = 5.0;
    A(2, 1) = -3.0;
    A(2, 2) = 1.0;
    return A;
}

inline void printSingleExperimentTableHeader() {
    std::cout << std::left << std::setw(8) << "n" << std::setw(18)
              << "Gauss no pivot" << std::setw(18) << "Gauss pivot"
              << std::setw(16) << "LU decomp" << std::setw(16) << "LU solve"
              << std::setw(16) << "LU total" << '\n';
    printSeparator();
}

inline void printMultiExperimentTableHeader() {
    std::cout << std::left << std::setw(8) << "k" << std::setw(24)
              << "Gauss pivot total" << std::setw(18) << "LU decomp"
              << std::setw(20) << "LU solve all b" << std::setw(16)
              << "LU total" << '\n';
    printSeparator();
}

inline void printAccuracyTableHeader() {
    std::cout << std::left << std::setw(24) << "Method" << std::setw(24)
              << "Relative error" << std::setw(24) << "Residual norm" << '\n';
    printSeparator(72);
}

inline void printSingleExperimentRow(Size n, double no_pivot_time,
                                     double pivot_time,
                                     double lu_decompose_time,
                                     double lu_solve_time) {
    const double lu_total = lu_decompose_time + lu_solve_time;

    std::cout << std::fixed << std::setprecision(3) << std::left
              << std::setw(8) << n << std::setw(18) << no_pivot_time
              << std::setw(18) << pivot_time << std::setw(16)
              << lu_decompose_time << std::setw(16) << lu_solve_time
              << std::setw(16) << lu_total << '\n';
}

inline void printMultiExperimentRow(Size b_count, double gauss_time,
                                    double lu_decompose_time,
                                    double lu_solve_time) {
    const double lu_total = lu_decompose_time + lu_solve_time;

    std::cout << std::fixed << std::setprecision(3) << std::left
              << std::setw(8) << b_count << std::setw(24) << gauss_time
              << std::setw(18) << lu_decompose_time << std::setw(20)
              << lu_solve_time << std::setw(16) << lu_total << '\n';
}

inline void printAccuracyRow(const char* method_name, double relative_error,
                             double residual) {
    std::cout << std::scientific << std::setprecision(6) << std::left
              << std::setw(24) << method_name << std::setw(24)
              << relative_error << std::setw(24) << residual << '\n';
}

inline double measureGaussNoPivotTime(const Matrix& A, const Vector& b) {
    return measureExecutionTime([&]() { solveGaussNoPivot(A, b); });
}

inline double measureGaussPivotTime(const Matrix& A, const Vector& b) {
    return measureExecutionTime([&]() { solveGaussPartialPivot(A, b); });
}

inline double measureLUDecomposeTime(const Matrix& A, Matrix& L, Matrix& U) {
    return measureExecutionTime([&]() { luDecompose(A, L, U); });
}

inline double measureLUSolveTime(const Matrix& L, const Matrix& U,
                                 const Vector& b) {
    return measureExecutionTime([&]() { solveViaLU(L, U, b); });
}

inline void runSelfChecks() {
    printSectionHeader("Self-check");

    const Matrix A = createSelfCheckMatrix();
    const Vector x_exact = createKnownSolution();
    const Vector b = multiply(A, x_exact);

    const Vector x_gauss_no_pivot = solveGaussNoPivot(A, b);
    const Vector x_gauss_pivot = solveGaussPartialPivot(A, b);
    const Vector x_lu = solveViaLU(A, b);

    requireSmallValue(relativeErrorNorm(x_gauss_no_pivot, x_exact), 1e-10,
                      "Self-check failed: Gauss without pivoting is inaccurate");
    requireSmallValue(relativeErrorNorm(x_gauss_pivot, x_exact), 1e-10,
                      "Self-check failed: Gauss with pivoting is inaccurate");
    requireSmallValue(relativeErrorNorm(x_lu, x_exact), 1e-10,
                      "Self-check failed: LU solution is inaccurate");

    Matrix L;
    Matrix U;
    luDecompose(A, L, U);
    const Matrix LU = multiply(L, U);
    const double lu_difference = matrixMaxAbsDifference(A, LU);
    const double lu_residual = residualNorm(A, x_lu, b);

    requireSmallValue(lu_difference, 1e-10,
                      "Self-check failed: A and L * U differ more than expected");
    requireSmallValue(lu_residual, 1e-10,
                      "Self-check failed: residual is too large");

    std::cout << "Small system solved successfully.\n";
    std::cout << "max|A - L*U| = " << std::scientific << lu_difference << '\n';
    std::cout << "Residual norm = " << lu_residual << '\n';
    std::cout << std::defaultfloat;
}

inline void runSingleSystemExperiment() {
    printSectionHeader("Experiment 1: one system, dense random matrix");

    const Size sizes[] = {100, 200, 500, 1000};
    const unsigned int matrix_seed_base = 20260317U;
    const unsigned int b_seed_base = 17032026U;

    std::cout << "Uniform[-1, 1], фиксированные seed, время в миллисекундах.\n";
    printSingleExperimentTableHeader();

    for (Size index = 0; index < 4; ++index) {
        const Size n = sizes[index];
        bool solved = false;

        for (unsigned int attempt = 0; attempt < 10 && !solved; ++attempt) {
            const unsigned int matrix_seed =
                matrix_seed_base + static_cast<unsigned int>(index) * 100U + attempt;
            const unsigned int b_seed =
                b_seed_base + static_cast<unsigned int>(index) * 100U + attempt;

            const Matrix A = randomMatrix(n, matrix_seed);
            const Vector b = randomVector(n, b_seed);

            try {
                const double no_pivot_time = measureGaussNoPivotTime(A, b);
                const double pivot_time = measureGaussPivotTime(A, b);

                Matrix L;
                Matrix U;
                const double lu_decompose_time = measureLUDecomposeTime(A, L, U);
                const double lu_solve_time = measureLUSolveTime(L, U, b);

                printSingleExperimentRow(n, no_pivot_time, pivot_time,
                                         lu_decompose_time, lu_solve_time);
                solved = true;
            } catch (const char*) {
                if (attempt == 9) {
                    throw "Не удалось завершить Experiment 1: слишком много неудачных генераций матрицы";
                }
            }
        }
    }

    std::cout << std::defaultfloat;
}

inline void runMultipleBExperiment() {
    printSectionHeader("Experiment 2: benefit of LU for multiple vectors b");

    const Size n = 500;
    const Size b_counts[] = {1, 10, 100};
    const unsigned int matrix_seed_base = 31032026U;

    Matrix A;
    unsigned int matrix_seed = matrix_seed_base;
    bool matrix_found = false;

    for (unsigned int attempt = 0; attempt < 10 && !matrix_found; ++attempt) {
        matrix_seed = matrix_seed_base + attempt;
        A = randomMatrix(n, matrix_seed);

        try {
            Matrix L;
            Matrix U;
            luDecompose(A, L, U);
            matrix_found = true;
        } catch (const char*) {
        }
    }

    if (!matrix_found) {
        throw "Не удалось подобрать матрицу для эксперимента с несколькими правыми частями";
    }

    std::cout << "Размер матрицы n = 500, matrix_seed = " << matrix_seed << '\n';
    printMultiExperimentTableHeader();

    for (Size index = 0; index < 3; ++index) {
        const Size b_count = b_counts[index];
        const unsigned int b_seed_base =
            41032026U + static_cast<unsigned int>(index) * 1000U;

        const double gauss_time = measureExecutionTime([&]() {
            for (Size b_index = 0; b_index < b_count; ++b_index) {
                const Vector b =
                    randomVector(n, b_seed_base + static_cast<unsigned int>(b_index));
                solveGaussPartialPivot(A, b);
            }
        });

        Matrix L;
        Matrix U;
        const double lu_decompose_time = measureLUDecomposeTime(A, L, U);

        const double lu_solve_time = measureExecutionTime([&]() {
            for (Size b_index = 0; b_index < b_count; ++b_index) {
                const Vector b =
                    randomVector(n, b_seed_base + static_cast<unsigned int>(b_index));
                solveViaLU(L, U, b);
            }
        });

        printMultiExperimentRow(b_count, gauss_time, lu_decompose_time,
                                lu_solve_time);
    }

    std::cout << std::defaultfloat;
}

inline void runHilbertExperiment() {
    printSectionHeader("Experiment 3: accuracy on Hilbert matrices");

    const Size sizes[] = {5, 10, 15};
    const double epsilon = 1e-18;

    std::cout << "Для этого эксперимента используется epsilon = "
              << std::scientific << epsilon
              << " чтобы не обрывать вычисления на малых, но ненулевых pivot.\n";

    for (Size index = 0; index < 3; ++index) {
        const Size n = sizes[index];
        const Matrix H = hilbertMatrix(n);
        const Vector x_exact = Vector::ones(n);
        const Vector b = multiply(H, x_exact);

        const Vector x_no_pivot = solveGaussNoPivot(H, b, epsilon);
        const Vector x_pivot = solveGaussPartialPivot(H, b, epsilon);
        const Vector x_lu = solveViaLU(H, b, epsilon);

        std::cout << '\n' << "n = " << n << '\n';
        printAccuracyTableHeader();
        printAccuracyRow("Gauss no pivot",
                         relativeErrorNorm(x_no_pivot, x_exact),
                         residualNorm(H, x_no_pivot, b));
        printAccuracyRow("Gauss partial pivot",
                         relativeErrorNorm(x_pivot, x_exact),
                         residualNorm(H, x_pivot, b));
        printAccuracyRow("LU no pivot", relativeErrorNorm(x_lu, x_exact),
                         residualNorm(H, x_lu, b));
    }

    std::cout << std::defaultfloat;
}

inline void runAllExperiments() {
    runSingleSystemExperiment();
    runMultipleBExperiment();
    runHilbertExperiment();
}
