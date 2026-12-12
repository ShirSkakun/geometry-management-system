#ifndef SHAPE_STATISTICS_H
#define SHAPE_STATISTICS_H
#include "ShapeCollection.h"
#include <functional>

class ShapeStatistics {
public:
    using Filter = std::function<bool(const Shape&)>;
    static int totalArea(const ShapeCollection& shapes, const Filter& filter = {});
    static int totalPerimeter(const ShapeCollection& shapes, const Filter& filter = {});
    static int totalCircleArea(const ShapeCollection& shapes);
    static int totalSquarePerimeter(const ShapeCollection& shapes);
};
#endif
