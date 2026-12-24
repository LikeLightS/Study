#include <iostream>
#include "Class.h"
using namespace std;
int main()
{
    Room rooms[3] = { Room("R100", "Lecture Theatre"),
    Room("R101", "Meeting Room"),
    Room("R102", "Discussion Room") };
    RoomIndexer roomidx(rooms, 3);

    Room r = roomidx[1]; //calling the indexer that accepts int as the parameter
    Room r1 = roomidx["R101"]; //calling the indexer with string data type
    Room r2 = roomidx.get("R102"); //using lambda as the conversion function
    cout << r.getRoomNo() << endl;

    auto newLambda = [](std::string aKey) -> size_t{
        //a conversion process that converts a desc to index
        size_t index = 0;
        return index;
    };
    
    Room r3 = roomidx.get("Meeting Room", newLambda);
    return 0;
}