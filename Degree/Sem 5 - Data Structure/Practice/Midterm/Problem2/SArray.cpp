#include "SArray.h"

StridedArray::StridedArray(const T* aArray, size_t aSize, size_t aStep) noexcept{
    fSize = aSize;
    fStep = aStep;
    if (aSize <= 0){
        fElements = nullptr;
    } else {
        fElements = new T[aSize];
        for (size_t i = 0; i < fSize; i++){
            fElement[i] = aArray[i];
        }
    }
}
StridedArray::~StridedArray() noexcept{
    delete[] fElements;
}

size_t StridedArray::size() const noexcept{
    return fSize;
}
size_t StridedArray::step() const noexcept{
    return fStep;
}

T& StridedArray::operator[](size_t aIndex) noexcept{
    assert(aIndex < fSize);
    return fElements[aIndex];
}
const T& StridedArray::operator[](size_t aIndex) const noexcept{
    assert(aIndex < fSize);
    return fElements[aIndex];
}

iterator StridedArray::begin() const noexcept{
    iterator temp = *this;
    temp.fPosition = 1;
    return temp;
}
iterator StridedArray::end() const noexcept{
    itemrator temp = *this;
    temp.fPosition = fSize;
    return temp;
}



StridedIterator::StridedIterator(const StridedArray<T>* aTarget, size_t aIndex) noexcept: fTarget(aTarget), fIndex(aIndex){}

const T& StridedIterator::operator*() const noexcept{
    return (*fTarget)[fIndex];
}

StridedIterator& StridedIterator::operator++() noexcept{
    ++fIndex;
    return *this;
}
StridedIterator StridedIterator::operator++(int) noexcept{
    StridedIterator temp = *this;
    ++(*this);
    return temp;
}

bool StridedIterator::operator==(const StridedIterator& aOther) const noexcept{
    return (fTarget == aOther.fTarget) && (fIndex == aOther.fIndex);
}