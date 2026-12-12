/*
 *
 * Class: Quad
 * Description: A concrete derived class inheriting from Shape that represents
 * a quadrilateral geometry. It extends the base shape by managing four distinct
 * rib lengths (up, down, right, left) and implements the inherited pure virtual
 * functions to provide specific calculations for the quad's area and perimeter
 * based on its dimensions.
 */
#pragma warning(disable : 4996)
#include <iostream>
using namespace std;
#include "Circle.h"
#include <string.h>

Circle::Circle(double r, const char* sn) :Shape(sn)
{
	// Purpose: Constructor for the Circle class. Initializes the radius and invokes the base Shape constructor to set the name.
	// Input: r (double) - The radius value of the circle. sn (const char*) - The name of the circle.
	this->m_radius = r;
}
Circle::Circle(const Circle& other):Shape(other)						
{
	// Purpose: Copy constructor for the Circle class. Copies the radius and invokes the base Shape copy constructor to copy the name and center point.
	// Input: other (const Circle&) - Reference to the source Circle object being copied.
	this->m_radius = other.m_radius;
}
Circle::~Circle()
{
	// Purpose: Destructor for the Circle class. Cleans up circle-specific resources (base class destructor is called automatically).
	// Input: None. 
}

double Circle::getRadius() const	
{
	// Purpose: Returns the radius of the circle.
	// Input: None.
	return this->m_radius;
}
void Circle::setRadius(double r)	
{
	// Purpose: Sets a new radius for the circle.
	// Input: r (double) - The new radius value to assign.
	this->m_radius = r;
}

int Circle::calcArea() const
{
	// Purpose: Calculates and returns the area of the circle using the global PI constant (PI * r^2).
	// Input: None.
	return int(PI * this->m_radius * this->m_radius);
}
int Circle::calcPerimeter() const
{
	// Purpose: Calculates and returns the perimeter/circumference of the circle using the global PI constant (2 * PI * r).
	// Input: None.
	return int(PI * 2 * this->m_radius);
}

Circle operator+(int r, const Circle& other)
{
	// Purpose: Overloaded global addition operator (friend) that returns a new Circle with an increased radius, preserving the original name and center point.
	// Input: r (int) - The value to add to the radius. other (const Circle&) - Reference to the source Circle object.
	Circle newCircle(other);
	newCircle.setRadius(other.getRadius() + r);
	return newCircle;
}
const Circle& Circle::operator=(const Circle& other)
{
	// Purpose: Assignment operator for copying all attributes from another Circle object, including name, center point, and radius.
	// Input: other (const Circle&) - Reference to the source Circle object.
	if (this != &other)
	{
		this->setShape(other.getName(),other.getCenter());
		this->setRadius(other.getRadius());
		return *this;
	}
	else
		return *this;
	
}
const Circle& Circle::operator=(const char* name)
{
	// Purpose: Overloaded assignment operator that updates only the shape's name, leaving radius and center point unchanged.
	// Input: name (const char*) - The new name string to assign to the circle.
	this->setName(name);
	return *this;
}
std::unique_ptr<Shape> Circle::clone() const
{
    return std::make_unique<Circle>(*this);
}
