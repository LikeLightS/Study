#pragma once
#include "Mark.h"

class MarkIterator{
private:
    Mark* fSet;
    int fLength;
    int fIndex;

public:
    MarkIterator(Mark aSet[], int aLength, int aStart=0);

    const Mark& operator*() const;

    MarkIterator& operator++();
    MarkIterator operator++(int);
    bool operator==(const Mark& aOther);

    MarkIterator begin() const;
    MarkIterator end() const;
};