#ifndef GEOMETRY_VALIDATION_H
#define GEOMETRY_VALIDATION_H
#include <cmath>
#include <limits>
#include <stdexcept>
namespace geometry_detail {
inline double dimension(double value) {
    if (!std::isfinite(value) || value < 0)
        throw std::invalid_argument("Dimension must be finite and nonnegative");
    return value;
}
inline int metric(double value) {
    if (!std::isfinite(value) || value > std::numeric_limits<int>::max())
        throw std::overflow_error("Geometry metric exceeds integer range");
    return static_cast<int>(value);
}
}
#endif
