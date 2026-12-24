/*
Develop a program to manage student records by creating three separate files: Student.h, Student.cpp, and main.cpp.

1. Student.h (Class Declaration)
Declare a Student class containing the following:
    Private Data Members:
        name (string)
        marks (int)

    Constructors:
        A default constructor (initializes name to "Unknown" and marks to 0).
        A non-default (parameterized) constructor to set the name and marks.

    Standard Member Functions:
        getGrade(): Returns a char ('A', 'B', 'C', 'D', or 'F') based on the student's marks.

    Member Operator Overloads:
        operator>: Compares two students to see who has higher marks.
        operator==: Checks if two students have the exact same marks.

    Non-Member (Friend) Operator Overloads:
        operator>>: Allows reading a student's name and marks directly from std::cin.
        operator<<: Allows printing the student's name, marks, and grade directly to std::cout.

2. Student.cpp (Class Implementation)
Provide the implementations for all constructors, member functions, and operator overloads declared in Student.h.

3. main.cpp (Testing & Execution)
Write a main function that proves all your class features work:
Create one Student object using the default constructor, and another using the parameterized constructor.
Use cin (via your overloaded >> operator) to prompt the user to overwrite the default student's data.
Use cout (via your overloaded << operator) to display both students.

Write an if/else statement using your overloaded > and == operators to compare the two students and print out which student scored higher (or if they tied).
*/
#include <iostream>
#include "Student.h"

int main() {
    // 1. Create objects using both constructors
    Student student1;                  // Uses default constructor ("Unknown", 0)
    Student student2("Bob", 85);       // Uses parameterized constructor

    // 2. Test the overloaded >> (cin) operator
    std::cout << "Enter name and marks for Student 1 (e.g., Alice 92): ";
    std::cin >> student1;

    // 3. Test the overloaded << (cout) operator and getGrade()
    std::cout << "\n--- Student Records ---\n";
    std::cout << "Student 1:\n" << student1 << "\nGrade: " << student1.getGrade() << "\n\n";
    std::cout << "Student 2:\n" << student2 << "\nGrade: " << student2.getGrade() << "\n\n";

    // 4. Test the overloaded comparison operators (> and ==)
    std::cout << "--- Performance Comparison ---\n";
    if (student1 == student2) {
        std::cout << "Both students have the exact same marks.\n";
    } 
    else if (student1 > student2) {
        std::cout << "Student 1 scored higher than Student 2.\n";
    } 
    else {
        std::cout << "Student 2 scored higher than Student 1.\n";
    }

    return 0;
}