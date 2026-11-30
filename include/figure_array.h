#pragma once
#include <figure.h>
#include <cstddef>


class Figure_Array final {
public:
    Figure_Array() = default;
    ~Figure_Array();
    void add(Figure* figure);
    Figure_Array(const Figure_Array& other);
    Figure_Array(Figure_Array&& other) noexcept;
    Figure_Array& operator=(const Figure_Array& other);
    Figure_Array& operator=(Figure_Array&& other) noexcept;
    std::size_t size() const;
    bool empty() const;
    Figure& operator[](std::size_t i);
    const Figure& operator[](std::size_t i) const;
    void remove(std::size_t i);
    double totalMetric() const;
private:
    Figure** data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};
