/*
NOTE: This file is purely for examples of functions.
This file itself violates multiple C++ rules.
Such as: & parameter require const.
*/

#include <string>
#include <iostream>


// ================= Declaration (Abstract) ====================
class Student{
private:
    std::string fName;
    int fMark;

public:
    Student(); // Default constructor
    int operator+(Student &x); // Operator overloading
    friend int operator+(Student &x, Student &y); // Friend function

    int getMark(){ return fMark; }
};

int operator+ (Student &x, Student &y); // adhoc function


// ================= Implementation ==================
int Student::operator+(Student &x){
    int total = this->fMark + x.fMark;
    return total;
}

int operator+(Student &x, Student &y){
    int total = x.fMark + y.fMark;
    return total;
}

int operator+(Student &x, Student &y){
    int total = x.getMark() + y.getMark();
    return total;
}