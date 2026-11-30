#include "figure_array.h"
#include <limits>
#include <stdexcept>
#include <utility>

Figure_Array::~Figure_Array() {
    for (std::size_t i = 0; i < size_; ++i) {
        delete data_[i];
    }
    delete[] data_;
}

void Figure_Array::add(Figure *figure) {
    if (figure == nullptr) {
        throw std::invalid_argument("Figure must not be null");
    }
    for (std::size_t i = 0; i < size_; ++i) {
        if (data_[i] == figure) {
            throw std::invalid_argument("Figure is already in the array");
        }
    }

    if (size_ == capacity_) {
        if (capacity_ > std::numeric_limits<std::size_t>::max() / 2) {
            throw std::length_error("Figure array is too large");
        }
        std::size_t capacity = 1;
        if (capacity_ != 0) {
            capacity = capacity_ * 2;
        }
        Figure** data = new Figure*[capacity];
        for (std::size_t i = 0; i < size_; ++i) {
            data[i] = data_[i];
        }
        delete[] data_;
        data_ = data;
        capacity_ = capacity;
    }
    data_[size_] = figure;
    ++size_;
}


Figure_Array::Figure_Array(const Figure_Array &other) : Figure_Array() {
    if (other.capacity_ == 0) {
        return;
    }
    capacity_ = other.capacity_;
    data_ = new Figure*[capacity_];
    for (; size_ < other.size_; ++size_) {
        data_[size_] = other.data_[size_]->clone();
    }
}

Figure_Array::Figure_Array(Figure_Array &&other) noexcept {
    data_ = other.data_;
    capacity_ = other.capacity_;
    size_ = other.size_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

Figure_Array &Figure_Array::operator=(const Figure_Array &other) {
    if (this == &other) {
        return *this;
    }
    Figure_Array copy(other);
    return *this = std::move(copy);
}

Figure_Array& Figure_Array::operator=(Figure_Array &&other) noexcept {
    if (this == &other) {
        return *this;
    }
    for (std::size_t i = 0; i < size_; ++i) {
        delete data_[i];
    }
    delete[] data_;
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
    return *this;
}

std::size_t Figure_Array::size() const {
    return size_;
}

bool Figure_Array::empty() const {
    return size_ == 0;
}

Figure& Figure_Array::operator[](std::size_t i) {
    if (i >= size_) {
        throw std::out_of_range("Figure index is out of range");
    }
    return *data_[i];
}

const Figure& Figure_Array::operator[](std::size_t i) const {
    if (i >= size_) {
        throw std::out_of_range("Figure index is out of range");
    }
    return *data_[i];
}

void Figure_Array::remove(std::size_t i) {
    if (i >= size_) {
        throw std::out_of_range("Figure index is out of range");
    }
    delete data_[i];
    for (std::size_t j = i; j + 1 < size_; ++j) {
        data_[j] = data_[j + 1];
    }
    --size_;
    data_[size_] = nullptr;
}

double Figure_Array::totalMetric() const {
    double total = 0.0;
    for (std::size_t i = 0; i < size_; ++i) {
        total += data_[i]->metric();
    }
    return total;
}

