/*
 *
 * Class: Point
 * Description: A fundamental class representing a 2D coordinate point (X, Y)
 * in a Cartesian plane. It provides essential geometric data encapsulation,
 * coordinate manipulation through getters and setters, and overloads arithmetic
 * and assignment operators to allow intuitive point math and seamless movement
 * of geometric centers.
 */

#pragma warning(disable : 4996)
#include <iostream>
using namespace std;
#include "Point.h"
#include <string.h>

Point::Point(int x, int y)
{
	// Purpose: Parameterized constructor for the Point class. Initializes the x and y coordinates of the point.
	// Input: x (int) - The x-coordinate value. y (int) - The y-coordinate value.
	this->m_x = x;
	this->m_y = y;
}
Point::Point(const Point& other)
{
	// Purpose: Copy constructor for the Point class. Performs a shallow copy of the x and y coordinates from another Point object.
	// Input: other (const Point&) - The source Point object to copy from.
	this->m_x = other.m_x;
	this->m_y = other.m_y;
}
Point::~Point()
{
	// Purpose: Destructor for the Point class. Cleans up upon object destruction (currently empty as no dynamic memory is allocated).
	// Input: None
}


int Point::getX() const
{
	// Purpose: Getter method for the x-coordinate. Retrieves the current value of x without modifying the object.
	// Input: None
	return this->m_x;
}
int Point::getY() const
{
	// Purpose: Getter method for the y-coordinate. Retrieves the current value of y without modifying the object.
	// Input: None
	return this->m_y;
}
void Point::setX(int x)//sets the x
{
	// Purpose: Setter method for the x-coordinate. Updates the x value of the point.
	// Input: x (int) - The new value for the x-coordinate.
	this->m_x = x;
}
void Point::setY(int y)//sets the y
{
	this->m_y = y;
}
void Point::setPoint(int x, int y)//sets the x and y
{
	// Purpose: Setter method for the y-coordinate. Updates the y value of the point.
	// Input: y (int) - The new value for the y-coordinate.
	setX(x);
	setY(y);
}
void Point::setPoint(const Point& other)//sets the point with other values
{
	// Purpose: Updates both the x and y coordinates of the point using the coordinate values from another Point object.
	// Input: other (const Point&) - The source Point object containing the new coordinate values.
	setX(other.m_x);
	setY(other.m_y);
}


bool Point::operator==(const Point& other) const//returns true if and only if the two points are equal
{
	// Purpose: Equality operator overload. Compares this point with another to check if both their x and y coordinates are exactly identical.
	// Input: other (const Point&) - The Point object to compare against.
	if (this->m_x == other.m_x and this->m_y == other.m_y)
		return true;
	return false;
}
bool Point::operator!=(const Point& other) const//returns true if and only if the two points are not equal
{
	// Purpose: Inequality operator overload. Checks if this point differs from another by negating the result of the equality operator.
	// Input: other (const Point&) - The Point object to compare against.
	return !(*this == other);
}
Point Point::operator+(int num) const//returns a new point with updated x(x+num) and y(y+num)
{
	// Purpose: Addition operator overload (Point + int). Creates and returns a new Point where the given integer is added to both the x and y coordinates of the current point.
	// Input: num (int) - The integer value to add to the coordinates.
	Point tempPoint(this->m_x + num, this->m_y + num);
	return tempPoint;
}
const Point& Point::operator+=(int num)//updates the point with x(x+num) and y(y+num) and returns the updated point
{
	// Purpose: Compound assignment operator overload (Point += int). Adds a given integer to both the x and y coordinates of the current point and returns a reference to the updated object.
	// Input: num (int) - The integer value to add to the coordinates.
	this->m_x = this->m_x + num;
	this->m_y = this->m_y + num;
	return *this;
}
Point::operator int() const//returns the sum of x and y
{
	// Purpose: Type conversion operator overload (cast to int). Converts the Point object into an integer by calculating and returning the sum of its x and y coordinates.
	// Input: None
	return this->m_x + this->m_y;
}
Point Point::operator+(const Point& other) const//adds coordinates (x,y) and returns a new point
{
	// Purpose: Addition operator overload (Point + Point). Creates and returns a new Point whose coordinates are the sum of the respective x and y coordinates of the two individual points.
	// Input: other (const Point&) - The Point object to add to the current point.
	return Point(this->m_x + other.m_x, this->m_y + other.m_y);
}
Point Point::operator++(int)//adds 1 to x and y and returns the updated point - postfix
{
	// Purpose: Postfix increment operator overload (Point++). Increments both coordinates by 1, but returns a temporary copy of the point as it was before the increment occurred.
	// Input: An unnamed dummy parameter (int) used strictly by the compiler to distinguish the postfix version from the prefix version.
	Point tempPoint(this->m_x, this->m_y);
	this->m_x++;
	this->m_y++;
	return tempPoint;
}
const Point& Point::operator++()//adds 1 to x and y and returns the updated point - prefix
{
	// Purpose: Prefix increment operator overload (++Point). Increments both the x and y coordinates of the point by 1 and returns a reference to the newly updated point.
	// Input: None
	this->m_x++;
	this->m_y++;
	return *this; 
}
Point operator*(int num, const Point& other)	//returns a new point with (x,y)*num
{
	// Purpose: Global multiplication operator overload (int * Point). Creates and returns a new Point where both coordinates of the given point are multiplied by the specified scalar integer.
	// Input: num (int) - The scalar integer multiplier. other (const Point&) - The Point object to be multiplied.
	return Point(other.m_x * num, other.m_y * num);
}
