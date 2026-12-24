#include "Class.h"
#include <cassert>

// Class Room
Room::Room(): fRoomNo("R000"), fDesc("Unknown") {}
Room::Room(const std::string& aRoomNo, const std::string& aDesc): fRoomNo(aRoomNo), fDesc(aDesc) {}

const std::string Room::getRoomNo() const {
    return fRoomNo;
}


// Class RoomIndexer
RoomIndexer::RoomIndexer(const Room aRoomList[], size_t aSize): fList(aRoomList), fSize(aSize) {}

const Room& RoomIndexer::operator[](size_t aIndex) const {
    if (aIndex < fSize){
        return fList[aIndex];
    } else {
        assert("Out of range.");
    }
}

const Room& RoomIndexer::operator[](const std::string& aKey) {
    char lastDigit = aKey[aKey.length() - 1];
    size_t idx = lastDigit - '0';
    if (idx < fSize){
        return (*this)[idx];
    } else {
        assert("Out of range.");
    }
}

const Room& RoomIndexer::get(const std::string& aKey, RoomMap aMapFunction) const {
    size_t idx = aMapFunction(aKey);
    return (*this)[idx];
}