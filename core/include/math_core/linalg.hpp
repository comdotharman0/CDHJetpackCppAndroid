#pragma once

#include <cmath>
#include <concepts>
#include <cstddef>
#include <numeric>
#include <span>
#include <stdexcept>

namespace math_core {

template <std::floating_point T>
[[nodiscard]] T dot_product(std::span<const T> left, std::span<const T> right) {
    if (left.size() != right.size()) {
        throw std::invalid_argument("dot product inputs must have equal lengths");
    }

    T result{};
    for (std::size_t i = 0; i < left.size(); ++i) {
        result += left[i] * right[i];
    }
    return result;
}

template <std::floating_point T>
[[nodiscard]] T l2_norm(std::span<const T> values) {
    T sum_of_squares{};
    for (const T value : values) {
        sum_of_squares += value * value;
    }
    return std::sqrt(sum_of_squares);
}

template <std::floating_point T>
[[nodiscard]] T mean(std::span<const T> values) {
    if (values.empty()) {
        throw std::invalid_argument("mean requires at least one value");
    }

    const T sum = std::accumulate(values.begin(), values.end(), T{});
    return sum / static_cast<T>(values.size());
}

}  // namespace math_core
