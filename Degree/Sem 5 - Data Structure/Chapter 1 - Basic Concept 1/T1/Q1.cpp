/*
Write a program for college admissions office. The user enters a numeric high school grade
point average (1.0 – 4.0), and an admission test score. Print the message “Accept” if the
student meets either of the following requirements:
- A grade point average of 3.0 or above and an admission test score of at least 60.
- A grade point average below 3.0 and an admission test score of at least 80.
If the student does not meet either of the qualification criteria, print “Reject”.
*/

#include <iostream>

using namespace std;

int main(){
    float grade;
    int testScore;

    cout << "Enter Average Grade (1.0 - 4.0): ";
    cin >> grade;
    cout << "Enter Test Score (0-100): ";
    cin >> testScore;

    cout << ((grade > 3.0 && testScore > 60 || grade < 3.0 && testScore > 80) ? "Accept" : "Reject");

    return 0;
}