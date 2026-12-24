#include "class_l41.h"


int main()
{
    Employee employees[] = {
        Employee(1, "Alice", 55000.00),
        Employee(2, "Bob", 62000.50),
        Employee(3, "Charlie", 48000.00),
        Employee(4, "Diana", 71000.25)
    };
    
    int empCount = sizeof(employees) / sizeof(employees[0]);

    EmployeeIterator iter(employees, empCount);
    double totalSalary = 0.0;

    while (iter != iter.end()){
        Employee rec = *iter;
        totalSalary += rec.getSalary();
        cout << *iter << endl;
        ++iter;
    }

    // for (EmployeeIterator it = iter.begin(); it != iter.end(); ++it)
    // {
    //     totalSalary += (*it).getSalary();
    // }

    std::cout << "Total Salary: $" << totalSalary << std::endl;

    return 0;
}