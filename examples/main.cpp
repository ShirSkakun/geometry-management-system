#include "Circle.h"
#include "Square.h"
#include "ShapeCollection.h"
#include <iostream>

int main() {
    Circle circle(3, "Circle A");
    Square square(2, 2, 2, 2, "Square B");
    ShapeCollection shapes;
    shapes.addShape(&circle);
    shapes.addShape(&square);
    for (int i = 0; i < shapes.getSize(); ++i) {
        const Shape& shape = *shapes[i];
        std::cout << shape.getName() << ": area=" << shape.calcArea()
                  << ", perimeter=" << shape.calcPerimeter() << '\n';
    }
    std::cout << "Total area: " << shapes.totalArea() << '\n';
}
