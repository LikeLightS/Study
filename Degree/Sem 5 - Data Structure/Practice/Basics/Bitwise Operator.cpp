#include <iostream>

using namespace std;

int main(){
    cout << "Bitwise Operator (They manipulate the bits itself)\n\n";
    cout << "10 & 3 = " << (10 & 3) << "\n    1010(10) & 0011(5) = 0010(2)\n    *Only the 2nd bits has '1' in both number.\n\n";
    
    cout << "10 | 3 = " << (10 | 3) << "\n    1010(10) | 0011(5) = 1011(11)\n    *1st, 2nd, 4th bits has '1' in one of the number.\n\n";
    
    cout << "10 << 3 = " << (10<<3) << "\n    x * 2^n => 10 * 2^3 = 60\n    *Shift to the left by a number of bits\n    *Each shift double the number.\n\n";

    cout << "60 >> 3 = " << (60>>3) << "\n    x / 2^n => 60 / 2^3 = 10\n    *Shift to the right by a number of bits\n   *Each shift half the number.\n\n";

    cout << "TLDR: & perform AND on each bits while | perform OR on each bits. Where 1s = True; 0s = False\n\n ";
    return 0;
}