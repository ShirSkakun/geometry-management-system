/*
 *
 * Class: allShapes
 * Description: A container class that manages a heterogeneous collection of
 * geometric shapes using a dynamic array of polymorphic Shape pointers (Shape**).
 * It handles automatic memory management (deep copies and comprehensive cleanups)
 * for its elements, facilitates shape operations like adding, removing, and indexing,
 * and leverages polymorphism to compute cumulative analytics such as total areas and perimeters.
 */
#pragma warning(disable : 4996)
#include <iostream>
using namespace std;
#include "allShapes.h"
#include "Quad.h"
#include "Square.h"
#include "Circle.h"
#include <string.h>


//Shape** m_arr;
//int		m_size;
allShapes::allShapes()
{
	// Purpose: Constructor for the allShapes class. Initializes an empty collection with zero elements and a null pointer.
	// Input: None.
	this->m_arr = nullptr;
	this->m_size = 0;
}
allShapes::allShapes(const allShapes& other)
{
	// Purpose: Copy constructor for allShapes. Performs a deep copy of the array and duplicates each individual shape dynamically.
	// Input: other (const allShapes&) - Reference to the source allShapes object to copy from.
	this->m_size = other.m_size;
	if (other.m_size == 0)
	{
		this->m_arr = nullptr;
		return;
	}
		
	this->m_arr = new Shape * [other.m_size];
	for (int i = 0; i < other.m_size; i++)
	{
		Circle* pCircle = dynamic_cast<Circle*>(other.m_arr[i]);
		if (pCircle != nullptr)
		{
			this->m_arr[i] = new Circle(*pCircle); 
			continue;
		}

		Quad* pQuad = dynamic_cast<Quad*>(other.m_arr[i]);
		if (pQuad != nullptr)
		{
			this->m_arr[i] = new Quad(*pQuad); 
			continue;
		}
	}
	
}
allShapes::~allShapes()
{
	// Purpose: Destructor for allShapes. Frees the dynamic memory allocated for each individual shape inside the array, and then deletes the pointer array itself to prevent memory leaks.
	// Input: None.
	for (int i = 0; i < this->m_size; i++)
	{
		delete this->m_arr[i];
	}
	delete [] this->m_arr;
	this->m_size = 0;
}

int allShapes::getSize() const
{
	// Purpose: Returns the current number of shapes stored in the collection.
	// Input: None.
	return this->m_size;
}

void allShapes::addShape(Shape* newShape)
{
	// Purpose: Adds a new shape to the collection using a deep copy, expanding the dynamic array safely.
	// Input: newShape (Shape*) - Pointer to the shape object to be duplicated and added.
	if (newShape == nullptr) 
		return;
	
	Shape** tempArr = new Shape * [this->m_size+1];

	for (int i = 0; i < this->m_size; i++)
	{
		tempArr[i] = this->m_arr[i];
	}
	
	Circle* pCircle = dynamic_cast<Circle*>(newShape);
	if (pCircle != nullptr)
	{
		tempArr[this->m_size] = new Circle(*pCircle);
	}
	else
	{
		Square* pSquare = dynamic_cast<Square*>(newShape);
		if (pSquare != nullptr)
		{
			tempArr[this->m_size] = new Square(*pSquare);
		}
		else
		{
			Quad* pQuad = dynamic_cast<Quad*>(newShape);
			if (pQuad != nullptr)
			{
				tempArr[this->m_size] = new Quad(*pQuad);
			}
		}
	}
	

	delete[] this->m_arr;
	this->m_arr = tempArr;
	this->m_size = this->m_size + 1;
	
}
void allShapes::removeShape(int index)
{
	// Purpose: Removes a shape by its index from the collection, manages memory deep cleanup, and shrinks the array.
	// Input: index (int) - The index of the shape to remove.
	Shape** tempArr = new Shape * [this->m_size - 1];
	int j = 0;
	for (int i = 0; i < this->m_size; i++)
	{
		if (i != index)
		{
			tempArr[j] = this->m_arr[i];
			j++;
		}	
	}
	delete this->m_arr[index];

	delete[] this->m_arr;
	this->m_arr = tempArr;
	this->m_size = this->m_size - 1;
}
int allShapes::totalArea() const
{
	// Purpose: Calculates and returns the cumulative area of all shapes in the collection.
	// Input: None.
	int sum = 0;
	for (int i = 0; i < this->m_size; i++)
	{
		sum = sum + this->m_arr[i]->calcArea();

	}
	return sum;
}

int allShapes::totalPerimeter() const
{ 
	// Purpose: Calculates and returns the cumulative perimeter of all shapes in the collection using polymorphic calls.
	// Input: None.
	int sum = 0;
	for (int i = 0; i < this->m_size; i++)
	{
		sum = sum + this->m_arr[i]->calcPerimeter();

	}
	return sum;
}
int allShapes::totalCircleArea() const
{
	// Purpose: Calculates and returns the cumulative area of only the Circle objects within the collection.
	// Input: None.
	int sum = 0;
	for (int i = 0; i < this->m_size; i++)
	{
		Circle* pCircle = dynamic_cast<Circle*>(this->m_arr[i]);
		if (pCircle != nullptr)
			sum = sum + this->m_arr[i]->calcArea();
	}
	return sum;
}
int allShapes::totalSquarePerimeter() const
{
	// Purpose: Calculates and returns the cumulative perimeter of only the Quad objects that qualify as a square (all ribs equal).
	// Input: None.
	int sum = 0;
	for (int i = 0; i < this->m_size; i++)
	{
		Square* pSquare = dynamic_cast<Square*>(this->m_arr[i]);
		if (pSquare != nullptr) //&& pQuad->isSquare())
			sum = sum + this->m_arr[i]->calcPerimeter();
	}
	return sum;
}

const allShapes& allShapes::operator+=(Shape* newS)
{
	// Purpose: Overloaded += operator to add a new shape to the collection by reusing the addShape method.
	// Input: newS (Shape*) - Pointer to the shape object to be added.
	this->addShape(newS);
	return *this;
}
Shape* allShapes::operator[](int ind) const						//returns the shape located at index ind
{
	// Purpose: Overloaded subscript operator to safely access and return a shape pointer by its index.
	// Input: ind (int) - The index of the shape to retrieve.
	if (ind < 0 || ind >= this->m_size)
		return nullptr;
	return this->m_arr[ind];
}


allShapes allShapes::operator+(const allShapes& other) const	//returns a new allShape with all elements located at this and other
{
	// Purpose: Overloaded + operator to combine two allShapes collections into a new third collection.
	// Input: other (const allShapes&) - The second shapes collection to merge with the current one.
	allShapes resultShapes;
	if (this->m_size == 0 && other.m_size == 0)
	{
		return resultShapes;
	}
	int size = this->m_size + other.m_size;
	Shape** tempArr = new Shape * [size];

	int i = 0;
	//copy from this
	for (i = 0; i < this->m_size; i++)
	{
		Circle* pCircle = dynamic_cast<Circle*>(this->m_arr[i]);
		if (pCircle != nullptr)
		{
			tempArr[i] = new Circle(*pCircle);
			continue;
		}

		Quad* pQuad = dynamic_cast<Quad*>(this->m_arr[i]);
		if (pQuad != nullptr)
		{
			tempArr[i] = new Quad(*pQuad);
			continue;
		}
	}


	//copy from other
	int j = 0;
	for (i =this->m_size ; i < size; i++)
	{
		Circle* pCircle = dynamic_cast<Circle*>(other.m_arr[j]);
		if (pCircle != nullptr)
		{
			tempArr[i] = new Circle(*pCircle);
			j++;
			continue;
		}

		Quad* pQuad = dynamic_cast<Quad*>(other.m_arr[j]);
		if (pQuad != nullptr)
		{
			tempArr[i] = new Quad(*pQuad);
			j++;
			continue;
		}
	}
		
	resultShapes.m_arr = tempArr;
	resultShapes.m_size = size;
	return resultShapes;
	
}
allShapes::operator int() const
{
	// Purpose: Type-cast operator to automatically return the total number of shapes when the object is cast to an integer.
	// Input: None.
	return this->m_size;
}