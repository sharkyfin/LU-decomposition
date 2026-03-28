#pragma once

#include "common.hpp"

template <class T>
class DynamicArray {
private:
    T* data_;
    Size size_;

public:
    DynamicArray() : data_(nullptr), size_(0) {}
    explicit DynamicArray(Size size)
        : data_(size > 0 ? new T[size]() : nullptr), size_(size) {}

    DynamicArray(Size size, const T& value) : DynamicArray(size) {
        fill(value);
    }

    DynamicArray(const DynamicArray& other) : DynamicArray(other.size_) {
        for (Size i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    DynamicArray(DynamicArray&& other)
        : data_(other.data_), size_(other.size_) {
        other.data_ = nullptr;
        other.size_ = 0;
    }

    ~DynamicArray() {
        delete[] data_;
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) {
            return *this;
        }

        delete[] data_;
        size_ = other.size_;
        data_ = size_ > 0 ? new T[size_]() : nullptr;

        for (Size i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }

        return *this;
    }

    DynamicArray& operator=(DynamicArray&& other) {
        if (this == &other) {
            return *this;
        }

        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        other.data_ = nullptr;
        other.size_ = 0;

        return *this;
    }

    Size size() const {
        return size_;
    }

    T& operator[](Size index) {
        return data_[index];
    }

    const T& operator[](Size index) const {
        return data_[index];
    }

    void resize(Size new_size) {
        if (new_size == size_) {
            return;
        }

        T* new_data = new_size > 0 ? new T[new_size]() : nullptr;
        const Size elements_to_copy = new_size < size_ ? new_size : size_;

        for (Size i = 0; i < elements_to_copy; ++i) {
            new_data[i] = data_[i];
        }

        delete[] data_;
        data_ = new_data;
        size_ = new_size;
    }

    void fill(const T& value) {
        for (Size i = 0; i < size_; ++i) {
            data_[i] = value;
        }
    }
};
