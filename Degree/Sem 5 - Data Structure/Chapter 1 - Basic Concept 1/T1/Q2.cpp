/*
Write a program that calculates and displays a person’s body mass index (BMI). The BMI is
often used to determine whether a person is overweight or underweight for his or her height.
A person’s BMI is calculated with the following formula:
        BMI = weight / height^2

Where weight is measured in kilograms and height is measured in meters. The program
should display a message indicating whether the person has optimal weight, is underweight,
or is overweight. The following table shows the BMI weight status:

BMI Weight Status
Below 18.5 Underweight
18.5 – 24.9 Normal
25 – 29.9 Overweight
30 and above Obese

Your program should read the necessary input from the user, calculate and display the BMI
for the user together with a message indicating the weight status of the user.
*/

#include <iostream>
using namespace std;

int main(){
    auto calculateBMI = [](float w, float h) {
        return w / (h * h);
    };

    float weight;
    float height;

    cout << "Enter the weight: ";
    cin >> weight;
    cout << "Enter the height (in meters): ";
    cin >> height;

    float bmi = calculateBMI(weight, height);
    string status;
    if (bmi < 18.5) { status = "Underweight"; }
    else if (bmi < 24.9) { status = "Normal"; }
    else if (bmi < 29.9) { status = "Overweight"; }
    else{ status = "Obese"; }

    cout << "The person is " << status;

    return 0;
}