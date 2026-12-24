#include "FibonacciSequenceIterator.h"

FibonacciSequenceIterator::FibonacciSequenceIterator(FibonacciSequence* aSequence, uint64_t aStart) noexcept 
: fSequence(aSequence), fIndex(aStart) {}

const uint64_t& FibonacciSequenceIterator::operator*() const noexcept{
    return **fSequence;
}

FibonacciSequenceIterator& FibonacciSequenceIterator::operator++() noexcept{
    if (fSequence){
        ++(*fSequence);
    }
    fIndex++;
    return *this;
}
FibonacciSequenceIterator FibonacciSequenceIterator::operator++(int) noexcept{
    FibonacciSequenceIterator temp = *this;
    ++(*this);
    return temp;
}

bool FibonacciSequenceIterator::operator==(const FibonacciSequenceIterator& aOther) const noexcept{
    return (fSequence == aOther.fSequence) && (fIndex == aOther.fIndex);
}

FibonacciSequenceIterator FibonacciSequenceIterator::begin() const noexcept{
    FibonacciSequenceIterator temp = *this;
    if (fSequence){
        (*fSequence).begin();
    }
    temp.fIndex = 0;
    return temp;
}
FibonacciSequenceIterator FibonacciSequenceIterator::end() const noexcept{
    FibonacciSequenceIterator temp = *this;
    temp.fIndex = MAX_FIBONACCI;
    return temp;
}