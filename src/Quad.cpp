/*
 *
 * Class: Quad
 * Description: A concrete derived class inheriting from Shape that represents
 * a quadrilateral geometry. It extends the base shape by managing four distinct
 * rib lengths (up, down, right, left) and implements the inherited pure virtual
 * functions to provide specific calculations for the quad's area and perimeter
 * based on its dimensions.
 */
#include "Quad.h"
#include "GeometryValidation.h"


Quad::Quad(double up, double down, double right, double left, const char* sn):Shape(sn)
{
	// Purpose: Constructor for the Quad class. Initializes the four ribs and passes the shape's name to the base Shape constructor.
	// Input: up (double) - Length of the top rib. down (double) - Length of the bottom rib. right (double) - Length of the right rib. left (double) - Length of the left rib. sn (const char*) - The name of the quad.
	this->m_up = geometry_detail::dimension(up);
	this->m_down = geometry_detail::dimension(down);
	this->m_right = geometry_detail::dimension(right);
	this->m_left = geometry_detail::dimension(left);
}
	
Quad::Quad(const Quad& other):Shape(other)
{
	// Purpose: Copy constructor for the Quad class. Copies the rib lengths and invokes the base Shape copy constructor to copy the name and center point.
	// Input: other (const Quad&) - Reference to the source Quad object being copied.
	this->m_up = other.m_up;
	this->m_down = other.m_down;
	this->m_right = other.m_right;
	this->m_left = other.m_left;
}
Quad::~Quad()						
{
	// Purpose: Destructor for the Quad class. Cleans up quad-specific resources (base class destructor is called automatically).
	// Input: None.
	
}


int Quad::calcArea() const
{
	// Purpose: Calculates and returns the area of the quadrilateral (right rib multiplied by up rib).
	// Input: None.
	return geometry_detail::metric(this->m_up * this->m_right);
}
int Quad::calcPerimeter() const
{
	// Purpose: Calculates and returns the perimeter of the quadrilateral (the sum of all four ribs).
	// Input: None.
	return geometry_detail::metric(this->m_up + this->m_down + this->m_left + this->m_right);
}

std::unique_ptr<Shape> Quad::clone() const
{
    return std::make_unique<Quad>(*this);
}
