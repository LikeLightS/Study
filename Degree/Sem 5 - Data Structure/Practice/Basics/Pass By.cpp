#include <iostream>
using namespace std;

int main(){
    cout << "=== Reference ( & ) ===\n";
    string food = "Lemon";
    string &fruit = food; // The reference of fruit is food's reference.
    cout << "food = " << food << "  |  fruit = " << fruit << "\n";
    cout << "food ref = " << &food << "  |  fruit ref = " << &fruit << "\n";

    cout << "=== Pointer ( * ) ===\n    Used to store the reference value";
    string *foodPtr = &food;
    cout << "foodPtr = " << foodPtr;
    cout << "*foodPtr = " << *foodPtr;

    cout << "=== new / delete ===\n    Used to allow cleanup\n    Normal variable lives in stack memory. While 'new' lives in heap memory\n    *has a better way of doing this...";
    string* foodNew = new string("Fries");
    string* foodArray = new string[3]{"Potato", "Pizza", "Orange"};
    delete foodNew;
    delete[] foodArray; // [] for array.

    return 0;
}