#include "math_core/dispatcher.hpp"
#include "math_core/linalg.hpp"

#include <array>
#include <cassert>
#include <cmath>
#include <iostream>
#include <span>
#include <string>

int main() {
    constexpr std::array<double, 3> left{1.0, 2.0, 3.0};
    constexpr std::array<double, 3> right{4.0, 5.0, 6.0};
    assert(std::fabs(math_core::dot_product<double>(left, right) - 32.0) < 1e-12);
    assert(std::fabs(math_core::l2_norm<double>(left) - std::sqrt(14.0)) < 1e-12);
    assert(std::fabs(math_core::mean<double>(left) - 2.0) < 1e-12);

    constexpr std::array<double, 4> inputs{1.0, 2.0, 3.0, 4.0};
    const std::span<const double> input_span{inputs};
    assert(math_core::execute(math_core::OpId::DotProductSelf, input_span) == "30");
    assert(math_core::execute(math_core::OpId::DotProductSplit, input_span) == "11");
    assert(math_core::execute(math_core::OpId::L2Norm, input_span) == "5.477225575");
    assert(math_core::execute(math_core::OpId::Mean, input_span) == "2.5");

    constexpr std::array<double, 3> invalid_split{1.0, 2.0, 3.0};
    assert(math_core::execute(math_core::OpId::DotProductSplit, invalid_split)
           .starts_with("Error:"));
    assert(math_core::execute(math_core::OpId::Mean, std::span<const double>{})
           .starts_with("Error:"));
    assert(math_core::execute(static_cast<math_core::OpId>(99), input_span)
           .starts_with("Error:"));

    std::cout << "All math_core tests passed.\n";
}
