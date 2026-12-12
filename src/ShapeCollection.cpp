#include "ShapeCollection.h"
#include "ShapeStatistics.h"
#include <stdexcept>

ShapeCollection::ShapeCollection(const ShapeCollection& other) {
    m_shapes.reserve(other.m_shapes.size());
    for (const auto& shape : other.m_shapes) addShape(shape.get());
}
ShapeCollection& ShapeCollection::operator=(const ShapeCollection& other) {
    if (this != &other) {
        ShapeCollection copy(other);
        m_shapes.swap(copy.m_shapes);
    }
    return *this;
}
int ShapeCollection::getSize() const { return static_cast<int>(m_shapes.size()); }
void ShapeCollection::addShape(const Shape* shape) {
    if (!shape) throw std::invalid_argument("Cannot add a null shape");
    auto copy = shape->clone();
    if (!copy) throw std::logic_error("Shape clone returned null");
    m_shapes.push_back(std::move(copy));
}
void ShapeCollection::removeShape(int index) {
    if (index < 0 || index >= getSize()) throw std::out_of_range("Invalid shape index");
    m_shapes.erase(m_shapes.begin() + index);
}
Shape* ShapeCollection::operator[](int index) {
    if (index < 0 || index >= getSize()) return nullptr;
    return m_shapes[static_cast<std::size_t>(index)].get();
}
const Shape* ShapeCollection::operator[](int index) const {
    if (index < 0 || index >= getSize()) return nullptr;
    return m_shapes[static_cast<std::size_t>(index)].get();
}
const ShapeCollection& ShapeCollection::operator+=(const Shape* shape) {
    addShape(shape);
    return *this;
}
ShapeCollection ShapeCollection::operator+(const ShapeCollection& other) const {
    ShapeCollection result(*this);
    for (const auto& shape : other.m_shapes) result.addShape(shape.get());
    return result;
}
ShapeCollection::operator int() const { return getSize(); }
int ShapeCollection::totalArea() const { return ShapeStatistics::totalArea(*this); }
int ShapeCollection::totalPerimeter() const { return ShapeStatistics::totalPerimeter(*this); }
int ShapeCollection::totalCircleArea() const { return ShapeStatistics::totalCircleArea(*this); }
int ShapeCollection::totalSquarePerimeter() const { return ShapeStatistics::totalSquarePerimeter(*this); }
