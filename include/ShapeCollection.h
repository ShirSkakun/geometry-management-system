#ifndef SHAPE_COLLECTION_H
#define SHAPE_COLLECTION_H
#include "Shape.h"
#include <vector>

// Owns independent copies of shapes. No knowledge of concrete shape types.
class ShapeCollection {
public:
    ShapeCollection() = default;
    ShapeCollection(const ShapeCollection& other);
    ShapeCollection& operator=(const ShapeCollection& other);
    ShapeCollection(ShapeCollection&&) noexcept = default;
    ShapeCollection& operator=(ShapeCollection&&) noexcept = default;
    ~ShapeCollection() = default;

    int getSize() const;
    void addShape(const Shape* shape);
    void removeShape(int index);
    Shape* operator[](int index);
    const Shape* operator[](int index) const;
    const ShapeCollection& operator+=(const Shape* shape);
    ShapeCollection operator+(const ShapeCollection& other) const;
    operator int() const;

    // Compatibility facade: calculations are delegated to ShapeStatistics.
    int totalArea() const;
    int totalPerimeter() const;
    int totalCircleArea() const;
    int totalSquarePerimeter() const;
private:
    std::vector<std::unique_ptr<Shape>> m_shapes;
};
#endif
