#pragma once
#include <string>
#include <functional>

class Room{
private:
    std::string fRoomNo; //unique field using the format R101,R102,R205 etc
    std::string fDesc; //the description of the room, example Meeting room
public:
    Room();
    Room(const std::string& aRoomNo, const std::string& aDesc);

    const std::string getRoomNo() const; //returns the no of the room
};


using RoomMap = std::function<size_t (const std::string&)>;

class RoomIndexer{
private:
    const Room* fList;
    size_t fSize;
public:
    RoomIndexer(const Room aRoomList[], size_t aSize);
    //indexer to retrieve a Room object using the index of the array
    const Room& operator[](size_t aIndex) const;
    const Room& operator[](const std::string& aKey);

    const Room& get(const std::string& aKey, 
        RoomMap aMapFunction = [](const std::string& aKey){
                                    char lastDigit = aKey[aKey.length() - 1];
                                    size_t idx = lastDigit - '0';
                                    return idx;
                                }
    ) const;
};