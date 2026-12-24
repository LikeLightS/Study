#include "Student.h"

Student::Student() noexcept: fName("Unknown"), fMark(0) {}
Student::Student(const std::string &aName, int aMark) noexcept : fName(aName), fMark(aMark) {}

char Student::getGrade() const noexcept{
    int marks = this->fMark;
    if (marks > 80){ return 'A'; }
    else if (marks > 60){ return 'B'; }
    else if (marks > 50){ return 'C'; }
    else if (marks > 40){ return 'D'; }
    else { return 'F'; }
}

bool Student::operator>(const Student &aStudent) const noexcept{
    return this->fMark > aStudent.fMark;
}

bool Student::operator>(const int aValue) const noexcept{
    return this->fMark > aValue;
}

bool Student::operator==(const Student &aStudent) const noexcept{
    return this->fMark == aStudent.fMark;
}

std::istream& operator>>(std::istream &aIStream, Student &aStudent){
    aIStream >> aStudent.fName >> aStudent.fMark;
    return aIStream;
}

std::ostream& operator<<(std::ostream &aOStream, const Student &aStudent){
    aOStream << "Name: " << aStudent.fName << "\nMarks: " << aStudent.fMark;
    return aOStream;
}