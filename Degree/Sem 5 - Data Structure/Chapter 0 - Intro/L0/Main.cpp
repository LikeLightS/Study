// Given
// CLI - g++ Main.cpp PrintIntArray.cpp -o Lab1
// Use CLI to pack both file together.

#include <cstddef>

extern void printIntArray( int aArray[], size_t aSize );

int main()
{
    int lArray[] = { 23, 4, 67, 1, 0, -20, 29, -100, 32, 99, -56 };
    size_t lSize = sizeof(lArray) / sizeof(int);
    
    printIntArray( lArray, lSize );
    
    return 0;
}
