#pragma once

#include <span>
#include <string>

namespace math_core {

enum class OpId : int {
    DotProductSelf = 0,
    DotProductSplit = 1,
    L2Norm = 2,
    Mean = 3,
};

[[nodiscard]] std::string execute(OpId op, std::span<const double> inputs);

}  // namespace math_core
