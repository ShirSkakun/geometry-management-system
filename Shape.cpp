/*
 *
 * Class: Shape
 * Description: An abstract base class (ABC) that defines the blueprint for all
 * geometric shapes in the system. It handles core properties like dynamic memory
 * allocation for the shape's name, a static counter for tracking the total number
 * of active shapes, and a 2D center point. It enforces a structural contract for
 * derived classes through pure virtual functions for area and perimeter calculations.
 */
#pragma warning(disable : 4996)
#include <iostream>
using namespace std;
#include "Shape.h"
#include <string.h>

int Shape::s_totalNumOfShapes = 0;

Shape::Shape(const char* sn)
{
	// Purpose: Constructor for the Shape class. Dynamically allocates memory for the shape's name, initializes it, and increments the global shape counter.
	// Input: sn (const char*) - The string representing the shape's name.
	this->m_shapeName = new char[strlen(sn) + 1];
	strcpy(this->m_shapeName, sn);
	s_totalNumOfShapes++;
}
Shape::Shape(const Shape& other)
{
	// Purpose: Copy constructor for the Shape class. Performs a deep copy of the shape's name, copies the center point, and increments the global shape counter.
	// Input: other (const Shape&) - Reference to the source Shape object being copied.
	this->m_centerPoint = other.m_centerPoint;
	this->m_shapeName = new char[strlen(other.getName()) + 1];
	strcpy(this->m_shapeName, other.m_shapeName);
	s_totalNumOfShapes++;
}

Shape::~Shape()	
{
	// Purpose: Destructor for the Shape class. Frees the dynamically allocated memory for the shape's name and decrements the global shape counter.
	// Input: None.
	delete[] this->m_shapeName;
	s_totalNumOfShapes--;
}
void Shape::setName(const char* name)
{
	// Purpose: Sets or updates the shape's name. Includes a self-assignment guard, frees old memory, and dynamically allocates memory for the new name.
	// Input: name (const char*) - The new name to assign to the shape.
	if (this->m_shapeName != name)
	{
		delete[] this->m_shapeName;
		this->m_shapeName = new char[strlen(name) + 1];
		strcpy(this->m_shapeName, name);
	}
}
void Shape::setCenter(const Point& p)	
{
	// Purpose: Updates the center point coordinate of the shape.
	// Input: p (const Point&) - Reference to the new Point object representing the center.
	this->m_centerPoint = p;
}
const char* Shape::getName() const
{
	// Purpose: Returns a read-only constant pointer to the shape's name to ensure encapsulation.
	// Input: None.
	return this->m_shapeName;
}
Point Shape::getCenter() const
{
	// Purpose: Returns a copy of the shape's center point coordinate.
	// Input: None.
	return this->m_centerPoint;
}
void Shape::setShape(const char* sn, const Point& other)
{
	// Purpose: Helper function that updates both the shape's name and its center point by leveraging existing setter methods.
	// Input: sn (const char*) - The new name. other (const Point&) - Reference to the new center point.
	setCenter(other);
	setName(sn);
}
int Shape::numOfShapes()
{
	// Purpose: Static member function that returns the total number of active Shape instances currently in memory.
	// Input: None.
	return s_totalNumOfShapes;
}

const Shape& Shape::operator=(const Shape& other)
{
	// Purpose: Assignment operator for the Shape class. Protects against self-assignment and performs a deep copy of the shape's attributes.
	// Input: other (const Shape&) - Reference to the source Shape object to assign from.
	if (this != &other)
	{
		this->setShape(other.getName(), other.getCenter());
	}
	return *this;
}
