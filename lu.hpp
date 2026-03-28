#pragma once

#include "matrix.hpp"
#include "vector.hpp"

inline Vector solveViaLU(const Matrix& L, const Matrix& U, const Vector& b,
                         double epsilon);

inline void validateSquareMatrix(const Matrix& matrix) {
    if (!matrix.isSquare()) {
        throw "Матрица должна быть квадратной";
    }
}

inline void validateTriangularSystem(const Matrix& matrix, const Vector& b) {
    validateSquareMatrix(matrix);

    if (matrix.rows() != b.size()) {
        throw "Размеры матрицы и правой части не совпадают";
    }
}

inline void luDecompose(const Matrix& A, Matrix& L, Matrix& U,
                        double epsilon = DEFAULT_EPSILON) {
    validateSquareMatrix(A);

    const Size n = A.rows();
    L = Matrix::identity(n);
    U = Matrix::zeros(n, n);

    for (Size i = 0; i < n; ++i) {
        for (Size col = i; col < n; ++col) {
            double sum = 0.0;
            for (Size k = 0; k < i; ++k) {
                sum += L(i, k) * U(k, col);
            }
            U(i, col) = A(i, col) - sum;
        }

        if (absValue(U(i, i)) <= epsilon) {
            throw "LU-разложение без перестановок невозможно: нулевой или слишком маленький pivot";
        }

        for (Size row = i + 1; row < n; ++row) {
            double sum = 0.0;
            for (Size k = 0; k < i; ++k) {
                sum += L(row, k) * U(k, i);
            }
            L(row, i) = (A(row, i) - sum) / U(i, i);
        }
    }
}

inline Vector forwardSubstitution(const Matrix& L, const Vector& b,
                                  double epsilon = DEFAULT_EPSILON) {
    validateTriangularSystem(L, b);

    const Size n = L.rows();
    Vector y(n, 0.0);

    for (Size i = 0; i < n; ++i) {
        double sum = b[i];
        for (Size j = 0; j < i; ++j) {
            sum -= L(i, j) * y[j];
        }

        if (absValue(L(i, i)) <= epsilon) {
            throw "Прямая подстановка невозможна: нулевой или слишком маленький элемент на диагонали";
        }

        y[i] = sum / L(i, i);
    }

    return y;
}

inline Vector backwardSubstitution(const Matrix& U, const Vector& y,
                                   double epsilon = DEFAULT_EPSILON) {
    validateTriangularSystem(U, y);

    const Size n = U.rows();
    Vector x(n, 0.0);

    for (Size row = n; row > 0; --row) {
        const Size i = row - 1;
        double sum = y[i];
        for (Size j = i + 1; j < n; ++j) {
            sum -= U(i, j) * x[j];
        }

        if (absValue(U(i, i)) <= epsilon) {
            throw "Обратная подстановка невозможна: нулевой или слишком маленький элемент на диагонали";
        }

        x[i] = sum / U(i, i);
    }

    return x;
}

inline Vector solveViaLU(const Matrix& A, const Vector& b,
                         double epsilon = DEFAULT_EPSILON) {
    Matrix L;
    Matrix U;
    luDecompose(A, L, U, epsilon);
    return solveViaLU(L, U, b, epsilon);
}

inline Vector solveViaLU(const Matrix& L, const Matrix& U, const Vector& b,
                         double epsilon = DEFAULT_EPSILON) {
    if (L.rows() != U.rows() || L.cols() != U.cols() || L.rows() != b.size()) {
        throw "Несовместимые размеры L, U и b";
    }

    return backwardSubstitution(U, forwardSubstitution(L, b, epsilon), epsilon);
}
