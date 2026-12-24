/*
Write a program to perform a simple linear search. The program should declare and initialize
an array of 10 integers. Prompt the user to enter a number to search. Then pass the number
entered and the array to a function called searchValue(). The function should return true if
the number is found in the array and false otherwise. The program should then display a
message indicating whether the number is found or not. The search should be repeated with
a new number entered by the user until the user enter a sentinel value (choose an appropriate
value for the sentine
*/
#include <iostream>
using namespace std;

bool searchValue(int numbers[], int input){
    for (int i = 0; i < 10; i++){
        if (numbers[i] == input){
            return true;
        }
    }
    return false;
}

int main(){
    int numbers[10] = {12, 35, 66, 43, 53, 46, 94, 21, 9, 31};
    int input;

    while (true){
        cout << "Enter a number to search : ";
        cin >> input;

        if (input == -1){ break; }

        bool isFound = searchValue(numbers, input);
        string message = isFound ? "The number is found in the array." : "The number is NOT found in the array.\nPlease try again.\n\n";
        cout << message;
    }

    cout << "Stopping Program";

    return 0;
}