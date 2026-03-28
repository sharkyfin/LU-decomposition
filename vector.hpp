#pragma once

#include "dynamic_array.hpp"

#include <iostream>

class Vector {
private:
    DynamicArray<double> data_;

public:
    Vector() = default;
    explicit Vector(Size size) : data_(size) {}

    Vector(Size size, double value) : data_(size, value) {}

    Size size() const {
        return data_.size();
    }

    double& operator[](Size index) {
        return data_[index];
    }

    const double& operator[](Size index) const {
        return data_[index];
    }

    void resize(Size new_size) {
        data_.resize(new_size);
    }

    void fill(double value) {
        data_.fill(value);
    }

    void swapElements(Size left, Size right) {
        const double temporary = data_[left];
        data_[left] = data_[right];
        data_[right] = temporary;
    }

    double l2Norm() const {
        double sum = 0.0;
        for (Size i = 0; i < size(); ++i) {
            sum += data_[i] * data_[i];
        }
        return sqrtValue(sum);
    }

    static Vector ones(Size size) {
        return Vector(size, 1.0);
    }
};

inline std::ostream& operator<<(std::ostream& os, const Vector& vector) {
    os << "[";
    for (Size i = 0; i < vector.size(); ++i) {
        if (i > 0) {
            os << ' ';
        }
        os << vector[i];
    }
    os << "]";
    return os;
}
