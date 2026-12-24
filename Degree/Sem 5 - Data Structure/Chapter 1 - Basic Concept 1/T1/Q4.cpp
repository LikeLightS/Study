/*
Write a program that includes 3 functions. The first function should ask a salesperson for the
daily sales ($), and then return this figure to the main program. The second function should
calculate the salesperson’s commission based on the following rates:

Sales Commission
0 – 999 3%
1000 – 2999 3.5%
3000 – up 4.5%

Then call the third function to display the daily sales and the commission.
*/

#include <iostream>
using namespace std;

int getDailySales(){
    int dailySales;
    cout << "Enter the number of daily sales: ";
    cin >> dailySales;
    return dailySales;
}

float calculateCommission(int dailySales){
    float commission;
    if (dailySales < 999){ commission = 3.0; }
    else if (dailySales < 2999){ commission = 3.5; }
    else if (dailySales > 2999){ commission = 4.5; }
    return commission;
}

void displayOutput(int dailySales, float commission){
    cout << "Daily Sales : " << dailySales << "   |   Commission : " << commission << "%";
}


int main(){
    int dailySales = getDailySales();
    float commission = calculateCommission(dailySales);
    displayOutput(dailySales, commission);

    return 0;
}