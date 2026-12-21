#include "math_core/dispatcher.hpp"

#include "math_core/linalg.hpp"

#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace math_core {
namespace {

std::string format_result(double result) {
    std::ostringstream output;
    output << std::setprecision(10) << result;
    return output.str();
}

}  // namespace

std::string execute(OpId op, std::span<const double> inputs) {
    try {
        switch (op) {
            case OpId::DotProductSelf:
                if (inputs.empty()) {
                    throw std::invalid_argument("dot product requires at least one value");
                }
                return format_result(dot_product<double>(inputs, inputs));

            case OpId::DotProductSplit:
                if (inputs.empty() || inputs.size() % 2 != 0) {
                    throw std::invalid_argument(
                        "split dot product requires a non-empty even number of values");
                }
                return format_result(dot_product<double>(
                    inputs.first(inputs.size() / 2),
                    inputs.subspan(inputs.size() / 2)));

            case OpId::L2Norm:
                if (inputs.empty()) {
                    throw std::invalid_argument("L2 norm requires at least one value");
                }
                return format_result(l2_norm<double>(inputs));

            case OpId::Mean:
                return format_result(mean<double>(inputs));
        }
        throw std::invalid_argument("unknown operation ID");
    } catch (const std::exception& error) {
        return "Error: " + std::string(error.what());
    }
}

}  // namespace math_core
