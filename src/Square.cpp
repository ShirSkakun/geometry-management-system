/*
 *
 * Class: Square
 * Description: A derived class inheriting from Quad that represents a square.
 * It routes its dimensions to the Quad constructor and implements specific
 * shifting operations for its coordinate center.
 */
#include "Square.h"
#include <stdexcept>

Square::Square(double up, double down, double right, double left, const char* sn) :Quad(up, down, right, left, sn)
{
	// Purpose: Constructor for the Square class. Routes parameters directly to the base Quad constructor.
	// Input: up, down, right, left (double) - Rib lengths. sn (const char*) - Shape name.
    if (up != down || up != right || up != left)
        throw std::invalid_argument("Square requires four equal sides");
}

Square::~Square()
{
	// Purpose: Destructor for the Square class.
	// Input: None.
}

void Square::shiftX(int x)	
{
	// Purpose: Shifts the center of the square by x (right and left).
	// Input: x (int) - The amount of units to shift along the X axis.
	this->setCenter(Point(this->getCenter().getX() + x, this->getCenter().getY()));
}

void Square::shiftY(int y)
{
	// Purpose: Shifts the center of the square by y (up and down).
	// Input: y (int) - The amount of units to shift along the Y axis.
	this->setCenter(Point(this->getCenter().getX(), this->getCenter().getY() + y));
}

std::unique_ptr<Shape> Square::clone() const
{
    return std::make_unique<Square>(*this);
}
