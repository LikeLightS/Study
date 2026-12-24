#include <iostream>

using namespace std;



int main(){
    cout << "=== Structure ===";
    struct Item{
        string name;
        float price;
    };
    Item item1;
    item1.name = "Potato";
    item1.price = 6.60;


    cout << "=== Enums ===";
    enum Level{LOW, MEDIUM, HIGH};
    enum Level itemLevel = MEDIUM; // Return 1 (MEDIUM)

    enum LevelNumber{SMALL = 10, MID, BIG = 100};
    enum LevelNumber itemMid = MID; // Return 11 *after SMALL (10)
    enum LevelNumber itemNumber = BIG; // Return 100 (BIG)

    return 0;
}