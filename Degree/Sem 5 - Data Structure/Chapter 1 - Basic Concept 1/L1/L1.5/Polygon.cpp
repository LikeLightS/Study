/*
The class Polygon is defined as follows: 
  #pragma once 
#include "Vector2D.h" 
#define MAX_VERTICES 30 
class Polygon 
{ 
private: 
Vector2D fVertices[MAX_VERTICES]; 
size_t fNumberOfVertices; 
 
public: 
 
Polygon() noexcept; 
void readData( std::istream& aIStream ); 
size_t getNumberOfVertices() const noexcept; 
const Vector2D& getVertex( size_t aIndex ) const; 
float getPerimeter() const noexcept; 
Polygon scale( float aScalar ) const noexcept; 
}; 

The class Polygon depends on class Vector2D, that is, the data type Polygon uses for its 
internal representation values of class Vector2D. In particular, we use a fix-sized array of 
2D vectors to store the required data. Please note, this is just one way to store the data. We 
will explore other approaches in the future as well. 
In addition to the array fVertices, which stores the 2D vector data, we need a counter to 
record the number of actual entries in the array fVertices. The count is a size_t value 
called fNumberOfVertices. We use size_t whenever we wish to use unsigned integers 
(i.e., values greater or equal to zero). 
The member functions of Polygon are defined as follows: 

• The constructor Polygon() has to initialize all member variables with sensible values. 
We  only  need  to  specify  the  value  for  fNumberOfVertices  here.  The  array 
fVertices gets  automatically  initialized  (via  the  default  constructor,  that  is,  the 
constructor that takes no arguments or the one where all arguments have a default 
value). Please note, arrays in C++ are initialized automatically, if and only if the base 
type of the array is a class type. We exploit this language feature here. The base type 
of array fVertices is class Vector2D. 
• The getter getNumberOfVertices() returns the value of fNumberOfVertices. 
The method is marked const to signify that this method is read-only, that is, it does 
not change any member variables. 
• The  getter  getVertex()  returns  the  2D  vector  stored  at  aIndex  in  array 
fVertices.  It  is  a  read-only  method.  In  addition,  we  return  a  reference  to  a  2D 
vector rather than a value copy. This is an important idiom in C++. The location of the 
actual 2D Vector is at position aIndex  in array fVertices. The getter 
getVertex() returns a reference to that location rather than copying the value into 
the caller space. This yields a very efficient data access method. In addition, the return 
value  is  marked  const to  indicate  that  the  caller  can  only  read  the  value.  Write 
operations are not permitted. 
• The method readData() inputs 2D vector from the input stream aIStream. We use 
formatted input to read the data. As control structure, we use a while statement. 
Every time we can successfully input data for the next vector, we have to increment 
fNumberOfVertices. The while loop stops when no more data can be fetched from 
the input, that is, the input reaches end-of-file. 
• The  function  getPerimeter()  computes  circumference  of  the  polygon.  The 
calculation requires a for-loop. The perimeter of the polygon is the sum of the lengths 
the vectors along the polygon boundary.
Starting at i=0 the first vertex vi, we grab the next vertex vi+1 and build a new vector 
segment = vi+1 – vi. The length of  segment is added to the perimeter of the 
polygon. We need to run this loop for all elements in  fVertices. You will need to 
use the modulus operator for the next vertex to guarantee that the value of i is in the 
interval [0, fNumberOfVertices). 
• The  function  scale() returns  a  new  polygon  in  which  the  vertices  (i.e.,  the  2D 
vectors) have been multiplied by aScalar. The function is read-only, that is, it does 
not alter any member variable. You should start with a copy of the polygon. Use the 
following technique to create a copy: 
Polygon Result = *this; 
The expression *this yields the current this object, which is used to initialize the 
value Result. Use a for-loop to multiply every 2D vector in fVertices by aScalar 
and assign the result to Result’s fVertices in turn (i.e., at the same index). 
At the end, return Result. 
 */
#include "Polygon.h"

Polygon::Polygon() noexcept: fNumberOfVertices(0) {};

void Polygon::readData( std::istream& aIStream ){
    while (aIStream >> fVertices[fNumberOfVertices]){
        fNumberOfVertices++;
    }
}

size_t Polygon::getNumberOfVertices() const noexcept{
    return fNumberOfVertices;
};

const Vector2D& Polygon::getVertex( size_t aIndex ) const{
    return fVertices[aIndex];
};

float Polygon::getPerimeter() const noexcept{
    float perimeter = 0.0f;
    for (int i = 0; i < fNumberOfVertices; i++){
        size_t nextIndex = (i + 1) % fNumberOfVertices; // Wrap back to 0 if exceed num of vertices.
        perimeter += (fVertices[i+1] - fVertices[i]).length();
    }
    return perimeter;
};

Polygon Polygon::scale( float aScalar ) const noexcept{
    Polygon result = *this;

    for (int i = 0; i < this->fNumberOfVertices; i++){
        result.fVertices[i] = result.fVertices[i] * aScalar;
    }
    return result;
};