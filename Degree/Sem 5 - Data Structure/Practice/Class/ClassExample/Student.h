#pragma once
#include <string>
#include <iostream>

class Student{
private:
    std::string fName;
    int fMark;

public:
    Student () noexcept;
    Student (const std::string &aName, int aMark) noexcept;

    char getGrade() const noexcept;

    bool operator>(const Student &aStudent) const noexcept;
    bool operator>(const int aValue) const noexcept;
    bool operator==(const Student &aStudent) const noexcept;

    friend std::istream& operator>>(std::istream &aIStream, Student &aStudent);
    friend std::ostream& operator<<(std::ostream &aOStream, const Student &aStudent);
};
