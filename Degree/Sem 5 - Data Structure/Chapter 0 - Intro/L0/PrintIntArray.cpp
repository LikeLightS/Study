#include <iostream>

void printIntArray ( int aArray[], size_t aSize){
    std::cout << "[";

    for (int i = 0; i < aSize; i++){
        std::cout << aArray[i];

        // Add comma after each digit except the last digit.
        if (i != aSize-1){ 
            std::cout << ", ";
        }
    }

    std::cout << ']' << std::endl;
}