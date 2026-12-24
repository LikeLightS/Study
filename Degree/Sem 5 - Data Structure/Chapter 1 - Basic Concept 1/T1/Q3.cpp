/*
Write a C++ program that prompt the user to enter several positive integer numbers. The
user should enter 0 if there is no more input. Invalid number entered should not be counted
as input. Determine and display the largest number among them.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void newVersion(){
    vector<int> numbers; // vector
    int value = 0;

    do{
        cout << "Enter a number: ";
        cin >> value;
        if (value > 0) { numbers.push_back(value); }
    } while (value != 0);

    cout << *max_element(numbers.begin(), numbers.end()); // algorithm
}

void oldVersion(){
    int numbers[100];
    int input = 0;
    int count = 0;

    do{
        cout << "Enter a positive integer: ";
        cin >> input;

        if (input == 0){
            break;
        } else if (input > 0){
            numbers[count] = input;
            count++;
        } else {
            cout << "Try again.";
        }
    } while (input != 0);

    float highestInput = numbers[0];
    for (int i = 1; i < count; i++){
        if (highestInput < numbers[i]){
            highestInput = numbers[i];
        }
    }

    cout << "Highest input value is " << highestInput;
}

int main(){
    oldVersion();

    return 0;
}