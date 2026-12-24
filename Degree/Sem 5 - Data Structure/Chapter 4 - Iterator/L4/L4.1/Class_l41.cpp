#include "Class_l41.h"


Employee::Employee(): id(100), name("Unknown"), salary(1000) {}
Employee::Employee(int aId, string aName, double aSalary) : id(aId), name(aName), salary(aSalary) {}

double Employee::getSalary(){
    return salary;
}

ostream& operator<<(ostream& aOStream, const Employee& aEmployee){
    aOStream << "ID: " << aEmployee.id << "\nName: " << aEmployee.name << "\nSalary: " << aEmployee.salary;
    return aOStream;
}

    // const Employee* fEmpList;
    // const int fSize;
    // int fIndex;
EmployeeIterator::EmployeeIterator(const Employee aEmpList[], const int aSize, int aStart) : fEmpList(aEmpList), fSize(aSize), fIndex(aStart) {}

const Employee& EmployeeIterator::operator*() const{
    return fEmpList[fIndex];
}
EmployeeIterator& EmployeeIterator::operator++(){
    fIndex++;
    return *this;
}
EmployeeIterator& EmployeeIterator::operator++(int){
    EmployeeIterator temp = *this;
    ++(*this);
    return temp;
}

bool EmployeeIterator::operator==(const EmployeeIterator& aOther) const{
    return fEmpList == aOther.fEmpList && fIndex == aOther.fIndex;
}
bool EmployeeIterator::operator!=(const EmployeeIterator& aOther) const{
    return !(*this == aOther);
}

EmployeeIterator EmployeeIterator::begin() const{
    return EmployeeIterator(fEmpList, fSize);

    // EmployeeIterator lEmp = *this;
    // lEmp.fIndex = 0;
    // return lEmp;
}
EmployeeIterator EmployeeIterator::end() const{
    return EmployeeIterator(fEmpList, fSize, fSize);

    // EmployeeIterator lEmp = *this;
    // lEmp.fIndex = fSize;
    // return lEmp;
}