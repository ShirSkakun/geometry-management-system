#include "ShapeStatistics.h"
#include "Circle.h"
#include "Square.h"
#include <limits>
#include <stdexcept>

namespace {
int sum(const ShapeCollection& shapes, const ShapeStatistics::Filter& filter,
        int (Shape::*metric)() const) {
    long long total = 0;
    for (int i = 0; i < shapes.getSize(); ++i) {
        const Shape& shape = *shapes[i];
        if (!filter || filter(shape)) {
            total += (shape.*metric)();
            if (total > std::numeric_limits<int>::max() || total < std::numeric_limits<int>::min())
                throw std::overflow_error("Aggregate exceeds integer range");
        }
    }
    return static_cast<int>(total);
}
}
int ShapeStatistics::totalArea(const ShapeCollection& shapes, const Filter& filter) {
    return sum(shapes, filter, &Shape::calcArea);
}
int ShapeStatistics::totalPerimeter(const ShapeCollection& shapes, const Filter& filter) {
    return sum(shapes, filter, &Shape::calcPerimeter);
}
int ShapeStatistics::totalCircleArea(const ShapeCollection& shapes) {
    return totalArea(shapes, [](const Shape& s) { return dynamic_cast<const Circle*>(&s) != nullptr; });
}
int ShapeStatistics::totalSquarePerimeter(const ShapeCollection& shapes) {
    return totalPerimeter(shapes, [](const Shape& s) { return dynamic_cast<const Square*>(&s) != nullptr; });
}
