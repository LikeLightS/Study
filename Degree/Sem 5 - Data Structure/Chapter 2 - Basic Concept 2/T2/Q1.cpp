/*
Question 1
Declare and implement a class named Circle. Each Circle object should have radius as its data
member. Include:
- a default constructor that sets the radius to 0.0
- a set function that takes as arguments the value for the radius of a circle
- a function that returns the radius
- a function that calculates and returns the area of the circle
- a function that calculates and return the diameter of the circle
- a function that calculates and returns the circumference of the circle.

Write the implementation of main function that instantiates a Circle object. Prompt the user
to enter the radius for the circle object and display all its information.
*/
#pragma once
#include <iostream>

class Circle {
private:
    float fRadius;
    const float PI = 3.142f;

public:
    // Constructor
    Circle ( float aRadius = 0.0f ) noexcept : fRadius(aRadius) {};
    
    Circle ( std::istream& aIStream ) : Circle() { aIStream >> *this; }
    friend std::istream& operator>>( std::istream& aIStream, Circle& aCircle ) {
        aIStream >> aCircle.fRadius;
        return aIStream;
    };

    // get / set
    float getRadius() const noexcept{ return fRadius; };
    void setRadius( const float& aRadius) noexcept { fRadius = aRadius; };

    float area( ) const noexcept { return fRadius * fRadius * PI; };
    float diameter( ) const noexcept { return 2 * fRadius; };
    float circumference( ) const noexcept { return diameter() * PI; } ;

    // friend std::ostream& operator<<( std::ostream& aOStream, const Circle& aCircle );
};

int main(){
    std::cout << "Enter the radius of the circle: ";
    Circle lCircle(std::cin);

    std::cout << "Radius : " << lCircle.getRadius() << std::endl;
    std::cout << "Area : " << lCircle.area() << std::endl;
    std::cout << "Diameter : " << lCircle.diameter() << std::endl;
    std::cout << "Circumference : " << lCircle.circumference() << std::endl;
}