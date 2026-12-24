#include <iostream>
#include <string>

using namespace std;

int main(){
    cout << "=== Inputs ===\n";
    string name;
    int age;
    cout << "Enter a Name w/ spaces:";
    getline(cin, name); // require <string>
    cout << "Enter age:";
    cin >> age;
    cout << "Name = " << name << "  |  Age = " << age << "\n\n\n";

    cout << "=== Displaying boolean ===\n";
    bool thisIsTrue = true;
    bool thisIsFalse = false;
    cout << "*Using noboolalpha (default)*\n";
    cout << "thisIsTrue = " << thisIsTrue << "    ||    thisIsFalse = " << thisIsFalse << "\n\n";
    
    cout << "*Using boolalpha*\n" << boolalpha;
    cout << "thisIsTrue = " << thisIsTrue << "    ||    thisIsFalse = " << thisIsFalse << "\n\n\n";


    cout << "=== Looping through an Array ===\n";
    int numbers[5] = {1, 2, 3, 4, 5};
    cout << "Using for(int i : arrayName)\n";
    for (int num : numbers){
        cout << "    Loop each number > " << num << "\n";
    }

    return 0;
}