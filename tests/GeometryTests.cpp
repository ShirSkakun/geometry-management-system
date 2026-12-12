#include "Circle.h"
#include "Square.h"
#include "ShapeCollection.h"
#include "ShapeStatistics.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
template<class Error, class Action>
void expectThrow(Action action) {
    try { action(); } catch (const Error&) { return; }
    throw std::runtime_error("Expected exception was not thrown");
}
// New shape demonstrates extension without modifying the collection.
class Triangle final : public Shape {
public:
    Triangle() : Shape("triangle") {}
    int calcArea() const override { return 6; }
    int calcPerimeter() const override { return 12; }
    std::unique_ptr<Shape> clone() const override { return std::make_unique<Triangle>(*this); }
};
void pointTests() {
    Point p(2, 3);
    require(p + Point(1, 2) == Point(3, 5), "point addition");
    require(p++ == Point(2, 3) && p == Point(3, 4), "postfix increment");
    require(++p == Point(4, 5), "prefix increment");
    require(2 * p == Point(8, 10), "scalar multiplication");
}
void geometryTests() {
    Circle c(3, "circle");
    require(c.calcArea() == 28 && c.calcPerimeter() == 18, "circle metrics");
    Quad q(4, 3, 4, 3);
    require(q.calcArea() == 16 && q.calcPerimeter() == 14, "legacy quad metrics");
    Square s(2, 2, 2, 2);
    s.shiftX(3); s.shiftY(-2);
    require(s.getCenter() == Point(3, -2), "square translation");
    require(s.calcArea() == 4 && s.calcPerimeter() == 8, "square metrics");
    c.setName(c.getName());
    require(std::string(c.getName()) == "circle", "self name assignment");
}
void copyTests() {
    Square s(2, 2, 2, 2, "square");
    ShapeCollection a; a.addShape(&s);
    s.setName("changed");
    require(std::string(a[0]->getName()) == "square", "add clones source");
    ShapeCollection b(a);
    require(dynamic_cast<Square*>(b[0]) != nullptr && b.totalSquarePerimeter() == 8, "copy retains square type");
    b[0]->setName("copy");
    require(std::string(a[0]->getName()) == "square", "copy independence");
    ShapeCollection merged = a + b;
    require(merged.getSize() == 2 && merged.totalSquarePerimeter() == 16, "merge retains square type");
    b = a; b = b;
    require(b.getSize() == 1 && b.totalSquarePerimeter() == 8, "assignment and self assignment");
    ShapeCollection empty;
    b = empty;
    require(b.getSize() == 0 && (empty + empty).getSize() == 0, "empty copy and merge");
}
void collectionTests() {
    Circle c(2); Square s(2,2,2,2); Triangle t;
    ShapeCollection shapes; shapes += &c; shapes += &s; shapes += &t;
    require(shapes.getSize() == 3 && shapes.totalArea() == 22, "heterogeneous collection");
    require(shapes.totalCircleArea() == 12 && shapes.totalSquarePerimeter() == 8, "filtered totals");
    require(ShapeStatistics::totalArea(shapes, [](const Shape& shape) {return dynamic_cast<const Triangle*>(&shape) != nullptr;}) == 6, "custom filter");
    ShapeCollection copy(shapes);
    require(dynamic_cast<Triangle*>(copy[2]) != nullptr && copy.totalPerimeter() == 32, "extensible cloning");
    shapes.removeShape(1);
    require(shapes.getSize() == 2 && shapes.totalSquarePerimeter() == 0, "remove square");
    require(shapes[-1] == nullptr && shapes[2] == nullptr, "invalid access");
}
void validationTests() {
    expectThrow<std::invalid_argument>([] { Circle c(-1); });
    expectThrow<std::invalid_argument>([] { Circle c(std::numeric_limits<double>::infinity()); });
    expectThrow<std::invalid_argument>([] { Circle c; c.setRadius(-1); });
    expectThrow<std::invalid_argument>([] { Quad q(-1, 2, 2, 2); });
    expectThrow<std::invalid_argument>([] { Square s(2, 2, 2, 3); });
    expectThrow<std::invalid_argument>([] { Circle c(1, nullptr); });
    expectThrow<std::overflow_error>([] { Circle c(1e100); c.calcArea(); });
    ShapeCollection empty;
    expectThrow<std::invalid_argument>([&] { empty.addShape(nullptr); });
    expectThrow<std::out_of_range>([&] { empty.removeShape(0); });
    Circle c; empty.addShape(&c);
    expectThrow<std::out_of_range>([&] { empty.removeShape(-1); });
    expectThrow<std::out_of_range>([&] { empty.removeShape(1); });
    require(empty.getSize() == 1, "invalid removal does not mutate collection");
}
void lifetimeTests() {
    int before = Shape::numOfShapes();
    {
        Circle c;
        ShapeCollection a; a.addShape(&c);
        ShapeCollection b(a);
        require(Shape::numOfShapes() == before + 3, "live shape count");
    }
    require(Shape::numOfShapes() == before, "all owned shapes destroyed");
}
}
int main(int argc, char** argv) {
    if (argc != 2) return 2;
    const std::string name = argv[1];
    try {
        if (name == "point") pointTests();
        else if (name == "geometry") geometryTests();
        else if (name == "copy") copyTests();
        else if (name == "collection") collectionTests();
        else if (name == "validation") validationTests();
        else if (name == "lifetime") lifetimeTests();
        else return 2;
        std::cout << name << ": passed\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << name << ": " << e.what() << '\n';
        return 1;
    }
}
