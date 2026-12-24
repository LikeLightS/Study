/*
Implement a class called CollegeDepartment. The class should have fields for the department
name (for example, “CADP”), The department dean’s name (For example, “Dr. Vincent Loh”),
an integer that holds the number of courses offered by the department (for example, 5), an
integer that holds the total number of students, and a string pointer that dynamically creates
a list of course codes depending on the number of courses stated earlier. An example of a
course code is “COS30008”.
Include a default constructor, an overloaded insertion operator (<<), and an overloaded
extraction operator (>>) that prompts the user for the department name, dean’s name, the
number of courses, and after dynamically creating the string list, prompt the course names as
well.
Overload the operator + that will add an integer to the total number of students for the
department. The operator should be used as follows:
CollegeDepartment dept1;
dept1 = dept1 + 200; //200 will be added to the total number of students
Overload also the > operator that determines which CollegeDepartment object has more
courses offered. Include also an overloaded = operator to assign one CollegeDepartment to
another.
Write a suitable main() function to test all the functions and operators for the class.
*/
#include <iostream>
#include <string>
#include <array>

class CollegeDepartment{
private:
    std::string fName;
    std::string fDeanName;
    int fNumOfCourse;
    int fNumOfStudent;
    std::string *fCourseCode;

public:
    CollegeDepartment() noexcept;
    ~CollegeDepartment() noexcept;

    friend std::ostream& operator<<(std::ostream aOStream, const CollegeDepartment &aColDept);
    friend std::istream& operator>>(std::istream &aIStream, CollegeDepartment &aColDept);

    CollegeDepartment& operator+(int aValue);

    bool operator>(const CollegeDepartment &aColDept) const;
    CollegeDepartment& operator=(const CollegeDepartment &aColDept) const;

};

CollegeDepartment::CollegeDepartment(std::string aName = "Unknown", std::string aDeanName = "John", int aNumOfCourse = 1, int aNumOfStudent = 1) 
: fName(aName), fDeanName(aDeanName), fNumOfCourse(aNumOfCourse), fNumOfStudent(aNumOfStudent){
    fCourseCode = new std::string[fNumOfCourse];
};

CollegeDepartment::~CollegeDepartment(){
    delete[] fCourseCode;
}

std::istream& operator>>(std::istream &aIStream, CollegeDepartment &aColDept){
    aIStream >> aColDept.fName >> aColDept.fDeanName >> aColDept.fNumOfCourse;
    for (int i = 0; i > aColDept.fNumOfCourse; i++){
        aIStream >> aColDept.fCourseCode[i];
    }
    return aIStream;
}

int CollegeDepartment::operator+(int aValue){
    return this->fNumOfStudent += aValue;
}
