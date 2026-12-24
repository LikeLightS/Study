/*
Write a program that declares and initialize a two-dimensional array with test data. The array
should have 4 rows and 5 columns. You may use either integer or floating-point data. The
program should have the following functions:

- getTotal() – This function should accept a two-dimensional array as argument and
return the total of all the values in the array.
- getAverage() – This function should accept a two-dimensional array as argument
and return the average of all the values in the array.
- getRowTotal() – This function should accept a two-dimensional array as its first
argument and an integer as its second argument representing the row index for
the array. The function should return the total of all the values in the specified
row in the array.
- getHighestInRow() – This function should accept a two-dimensional array as its
first argument and an integer as its second argument representing the row index
for the array. The function should return the highest value and its position in the
specified row in the array.
The program should call all the functions stated above and display the result
*/

#include <iostream>
using namespace std;

const int gRow = 4;
const int gCol = 5;

int getTotal(int aNumbers[gRow][gCol]){
    int lTotal = 0;
    for (int i = 0; i < gRow; i++){
        for (int j = 0; j < gCol; j++){
            lTotal += aNumbers[i][j];
        }
    }

    return lTotal;
}

float getAverage(int aNumbers[gRow][gCol]){
    return getTotal(aNumbers) / 20.0f;
}

int getRowTotal(int aNumbers[gRow][gCol], int aRowIndex){
    int lTotal = 0;
    for (int i = 0; i < gCol; i++){
        lTotal += aNumbers[aRowIndex][i];
    }

    return lTotal;
}

int getHighestInRow(int aNumbers[gRow][gCol], int aRowIndex, int &aIndex){
    int lValue = aNumbers[aRowIndex][0];
    for (int i=1; i<gCol; i++){
        if (aNumbers[aRowIndex][i] > lValue){
            lValue = aNumbers[aRowIndex][i];
            aIndex = i;
        }
    }
    return lValue;
}

int main(){
    int lNumbers[gRow][gCol] = {
        {1, 3, 5, 7, 9},
        {2, 4, 6, 8, 10},
        {11, 13, 15, 17, 19},
        {22, 24, 26, 28, 20}
    };
    int lIndex = 0;

    cout << "getTotal() = " << getTotal(lNumbers) << endl;
    cout << "getAverage() = " << getAverage(lNumbers) << endl;
    cout << "getRowTotal() = " << getRowTotal(lNumbers, 2) << endl;
    cout << "getHighestInRow() = " << getHighestInRow(lNumbers, 2, &lIndex) << endl;

    return 0;
}