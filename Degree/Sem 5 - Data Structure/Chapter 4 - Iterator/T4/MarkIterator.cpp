#include "MarkIterator.h"

MarkIterator::MarkIterator(Mark aSet[], int aLength, int aStart) : fSet(aSet), fLength(aLength), fIndex(aStart) {}

const Mark& MarkIterator::operator*() const{
    return fSet[fIndex];
}

MarkIterator& MarkIterator::operator++(){
    fIndex++;
    return *this;
}
MarkIterator MarkIterator::operator++(int){
    MarkIterator temp = *this;
    ++(*this);
    return temp;
}

bool MarkIterator::operator==(const Mark& aOther){
    return fSet[fIndex].getTest() == aOther.getTest() && fSet[fIndex].getExam() == aOther.getExam();
}

MarkIterator MarkIterator::begin() const{
    MarkIterator temp = *this;
    temp.fIndex = 0;
    return temp;
    
    // return MarkIterator(fSet, fLength);
}
MarkIterator MarkIterator::end() const{
    MarkIterator temp = *this;
    temp.fIndex = fLength;
    return temp;
    
    // return MarkIterator(fSet, fLength, fLength);
}

