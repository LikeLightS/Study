/*
For this question, you are going to write three classes and relate them through associations.

1. Create a Person class that includes fields for first name, last name, and age. Include a
non-default constructor and a display function.

2. Create a Date class that contains three integer data members to represent the
month, day, and year. Include also a non-default constructor and a display function for this
class.

3 Create a class called DentalAppointment. This class should have fields for patient (an
object of Person class above), date of the appointment (an object of the Date class above),
and the duration of the appointment in minutes. The DentalAppointment class should also
have a non-default constructor that receives the details of a Person, the details of a Date,
and the duration as parameters. It should also have a display function to display the details
of an appointment.

Write a main() function that creates a DentalAppointment object and display the details of
the appointment.
*/
#include <iostream>
#include <string>

class Person{
private:
    std::string fFirstName;
    std::string fLastName;
    int fAge;

public:
    Person(const std::string &aFirstName, const std::string &aLastName, int aAge) noexcept : 
        fFirstName(aFirstName), fLastName(aLastName), fAge(aAge) {}

    void display() const noexcept {
        std::cout << "First Name : " << fFirstName << std::endl;
        std::cout << "Last Name : " << fLastName << std::endl;
        std::cout << "Age Name : " << fAge << std::endl;
    }
};

class Date{
private:
    int fDay;
    int fMonth;
    int fYear;

public:
    Date (int aDay, int aMonth, int aYear) noexcept : fDay(aDay), fMonth(aMonth), fYear(aYear) {}

    void display() const noexcept {
        std::cout << "Date (DD/MM/YYYY) : " << fDay << "/" << fMonth  << "/" << fYear << std::endl;
    }
};

class DentalAppointment{
private:
    Person fPatient;
    Date fAppointment;
    int fDuration;

public:
    DentalAppointment (Person &aPatient, Date &aAppointment, int aDuration) noexcept :
        fPatient(aPatient), fAppointment(aAppointment), fDuration(aDuration) {}

    void display () const noexcept {
        fPatient.display();
        fAppointment.display();
        std::cout << "Duration (Mins) : " << fDuration << std::endl;
    }

};

int main(){
    DentalAppointment lFirstOne(Person("John", "Doe", 30), Date(11,2,2009), 60);

    lFirstOne.display();

    return 0;
}