#pragma once

#include "lu.hpp"

inline void validateLinearSystem(const Matrix& A, const Vector& b) {
    if (!A.isSquare()) {
        throw "Матрица системы должна быть квадратной";
    }

    if (A.rows() != b.size()) {
        throw "Размеры матрицы и правой части не совпадают";
    }
}

inline Vector solveGaussNoPivot(const Matrix& input_matrix,
                                const Vector& input_b,
                                double epsilon = DEFAULT_EPSILON) {
    validateLinearSystem(input_matrix, input_b);

    Matrix A = input_matrix;
    Vector b = input_b;
    const Size n = A.rows();

    for (Size pivot = 0; pivot < n; ++pivot) {
        if (absValue(A(pivot, pivot)) <= epsilon) {
            throw "Метод Гаусса без выбора ведущего элемента: нулевой или слишком маленький pivot";
        }

        for (Size row = pivot + 1; row < n; ++row) {
            const double factor = A(row, pivot) / A(pivot, pivot);
            A(row, pivot) = 0.0;

            for (Size col = pivot + 1; col < n; ++col) {
                A(row, col) -= factor * A(pivot, col);
            }

            b[row] -= factor * b[pivot];
        }
    }

    return backwardSubstitution(A, b, epsilon);
}

inline Vector solveGaussPartialPivot(const Matrix& input_matrix,
                                     const Vector& input_b,
                                     double epsilon = DEFAULT_EPSILON) {
    validateLinearSystem(input_matrix, input_b);

    Matrix A = input_matrix;
    Vector b = input_b;
    const Size n = A.rows();

    for (Size pivot = 0; pivot < n; ++pivot) {
        Size best_row = pivot;
        double best_value = absValue(A(pivot, pivot));

        for (Size row = pivot + 1; row < n; ++row) {
            const double candidate = absValue(A(row, pivot));
            if (candidate > best_value) {
                best_value = candidate;
                best_row = row;
            }
        }

        if (best_value <= epsilon) {
            throw "Метод Гаусса с выбором ведущего элемента: вырожденная или плохо обусловленная система";
        }

        A.swapRows(pivot, best_row);
        b.swapElements(pivot, best_row);

        for (Size row = pivot + 1; row < n; ++row) {
            const double factor = A(row, pivot) / A(pivot, pivot);
            A(row, pivot) = 0.0;

            for (Size col = pivot + 1; col < n; ++col) {
                A(row, col) -= factor * A(pivot, col);
            }

            b[row] -= factor * b[pivot];
        }
    }

    return backwardSubstitution(A, b, epsilon);
}
