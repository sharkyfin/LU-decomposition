#pragma once

#include "dynamic_array.hpp"

#include <iostream>

class Matrix {
private:
    Size index(Size row, Size col) const {
        return row * cols_ + col;
    }

    Size rows_;
    Size cols_;
    DynamicArray<double> data_;

public:
    Matrix() : rows_(0), cols_(0), data_() {}
    Matrix(Size rows, Size cols)
        : rows_(rows), cols_(cols), data_(rows * cols) {}

    Matrix(Size rows, Size cols, double value)
        : rows_(rows), cols_(cols), data_(rows * cols, value) {}

    Size rows() const {
        return rows_;
    }

    Size cols() const {
        return cols_;
    }

    bool isSquare() const {
        return rows_ == cols_;
    }

    double& operator()(Size row, Size col) {
        return data_[index(row, col)];
    }

    const double& operator()(Size row, Size col) const {
        return data_[index(row, col)];
    }

    void fill(double value) {
        data_.fill(value);
    }

    void swapRows(Size first_row, Size second_row) {
        if (first_row == second_row) {
            return;
        }

        for (Size col = 0; col < cols_; ++col) {
            const Size left_index = index(first_row, col);
            const Size right_index = index(second_row, col);
            const double temporary = data_[left_index];
            data_[left_index] = data_[right_index];
            data_[right_index] = temporary;
        }
    }

    static Matrix zeros(Size rows, Size cols) {
        return Matrix(rows, cols, 0.0);
    }

    static Matrix identity(Size size) {
        Matrix identity_matrix(size, size, 0.0);
        for (Size i = 0; i < size; ++i) {
            identity_matrix(i, i) = 1.0;
        }
        return identity_matrix;
    }
};

inline std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {
    for (Size i = 0; i < matrix.rows(); ++i) {
        os << "[";
        for (Size j = 0; j < matrix.cols(); ++j) {
            if (j > 0) {
                os << ' ';
            }
            os << matrix(i, j);
        }
        os << "]";
        if (i + 1 < matrix.rows()) {
            os << '\n';
        }
    }
    return os;
}
