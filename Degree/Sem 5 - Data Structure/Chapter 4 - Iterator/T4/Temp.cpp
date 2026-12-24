#include "Mark.h"
#include "MarkIterator.h"

Mark::Mark(double aTest, double aExam): fTest(aTest), fExam(aExam){}

double Mark::getTest() const{
    return fTest;
}
double Mark::getExam() const{
    return fExam;
}


MarkIterator::MarkIterator(Mark aSet[], int aLength, int aStart):
fSet(aSet), fLength(aLength), fIndex(aStart){}

const Mark& MarkIterator::operator*() const{
    return fSet[fIndex];
}

MarkIterator& MarkIterator::operator++(){
    ++fIndex;
    return *this;
}
MarkIterator MarkIterator::operator++(int){
    MarkIterator temp = *this;
    ++(*this);
    return temp;
}
bool MarkIterator::operator==(const Mark& aOther){
    return (fSet->getTest() == aOther.getTest()) && (fSet->getExam() == aOther.getExam());
}

MarkIterator MarkIterator::begin() const{
    return MarkIterator(fSet, fLength);
}
MarkIterator MarkIterator::end() const{
    return MarkIterator(fSet, fLength, fLength);
}