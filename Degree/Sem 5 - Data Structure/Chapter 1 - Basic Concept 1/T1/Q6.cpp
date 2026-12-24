/*
Write a program that creates a structure to store the following information about an event:
(a) Event id
(b) Event type (e.g. Birthday, Wedding, Meeting, etc)
(c) Location of the event
(d) Date of the event (consists of day, month, and year – declared as a separate
structure)
(e) Time of the event (consists of hour, minute, and second – declared as a separate
structure)
*/
#include <iostream>
using namespace std;

struct Date{
    int day;
    int month;
    int year;
};

struct Time{
    int hour;
    int minute;
    int second;
};

struct Event {
    int id;
    string type;
    string location;
    Date date;
    Time time;
};

int main() {
    Event myEvent = {
        101,
        "Birthday",
        "Community Center",
        {25, 12, 2026}, 
        {14, 30, 0} 
    };

    cout << "--- Event Details ---" << endl;
    cout << "ID: " << myEvent.id << endl;
    cout << "Type: " << myEvent.type << endl;
    cout << "Location: " << myEvent.location << endl;
    cout << "Date: " << myEvent.date.day << "/" << myEvent.date.month << "/" << myEvent.date.year << endl;
    cout << "Time: " << myEvent.time.hour << ":" << myEvent.time.minute << ":" << myEvent.time.second << endl;

    return 0;
}