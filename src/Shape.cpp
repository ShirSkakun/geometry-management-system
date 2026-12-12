#include "Shape.h"
#include <stdexcept>

namespace {
std::string checkedName(const char* name) {
    if (!name) throw std::invalid_argument("Shape name cannot be null");
    return name;
}
}

int Shape::s_totalNumOfShapes = 0;

Shape::Shape(const char* name) : m_shapeName(checkedName(name)) {
    ++s_totalNumOfShapes;
}
Shape::Shape(const Shape& other)
    : m_centerPoint(other.m_centerPoint), m_shapeName(other.m_shapeName) {
    ++s_totalNumOfShapes;
}
Shape::~Shape() { --s_totalNumOfShapes; }
void Shape::setName(const char* name) { m_shapeName = checkedName(name); }
void Shape::setCenter(const Point& p) { m_centerPoint = p; }
const char* Shape::getName() const { return m_shapeName.c_str(); }
Point Shape::getCenter() const { return m_centerPoint; }
void Shape::setShape(const char* name, const Point& center) {
    setName(name);
    setCenter(center);
}
int Shape::numOfShapes() { return s_totalNumOfShapes; }
const Shape& Shape::operator=(const Shape& other) {
    if (this != &other) {
        m_shapeName = other.m_shapeName;
        m_centerPoint = other.m_centerPoint;
    }
    return *this;
}
