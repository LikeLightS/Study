#include "FilteredArray.h"

// Class FilteredArray
template<typename T, typename Predicate>
FilteredArray<T, Predicate>::FilteredArray(size_t aCapacity, Predicate aPredicate) noexcept
: fCapacity(aCapacity), fPredicate(aPredicate), fElements(aCapacity > 0? new T[aCapacity]: nullptr){}
template<typename T, typename Predicate>
FilteredArray<T, Predicate>::~FilteredArray() noexcept{
    delete[] fElements;
}

template<typename T, typename Predicate>
size_t FilteredArray<T, Predicate>::capacity() const noexcept{
    return fCapacity;
}

template<typename T, typename Predicate>
T& FilteredArray<T, Predicate>::operator[](size_t aIndex) noexcept{
    return fElements[aIndex];
}
template<typename T, typename Predicate>
const T& FilteredArray<T, Predicate>::operator[](size_t aIndex) const noexcept{
    return fElements[aIndex];
}

template<typename T, typename Predicate>
size_t FilteredArray<T, Predicate>::countValid() const noexcept{
    size_t count = 0;
    for (size_t i = 0; i < fCapacity; ++i) {
        if (fPredicate(fElements[i])) {
            count++;
        }
    }
    // Since fElements is a pointer of an Object/Container. Not the array itself 
    // Unlike "int* fElement", it can move pointer value like fElement[i] to the next element in the address.
    // for (T value: fElements){ 
    //     if (fPredicate(value)){
    //         count++;
    //     }
    // }

    return count;
}


// Class FilteredArrayIterator
// Notes: begin() and end() is moved into this class instead.
template<typename T, typename Predicate>
FilteredArrayIterator<T, Predicate>::FilteredArrayIterator(const FilteredArray<T, Predicate>* aTarget, size_t aStart) noexcept
: fTarget(aTarget), fIndex(aStart){}

template<typename T, typename Predicate>
const T& FilteredArrayIterator<T, Predicate>::operator*() const noexcept{
    return (*fTarget)[fIndex]; 

    // fTarget is a ptr to the array, dereference it first
    // return const_cast<T&>(fTarget[fIndex])
}

template<typename T, typename Predicate>
FilteredArrayIterator<T, Predicate>& FilteredArrayIterator<T, Predicate>::operator++() noexcept{
    fStart++;
    return *this;
}
template<typename T, typename Predicate>
FilteredArrayIterator<T, Predicate> FilteredArrayIterator<T, Predicate>::operator++(int) noexcept{
    FilteredArrayIterator temp = *this;
    ++(*this);
    return temp;
}

template<typename T, typename Predicate>
bool FilteredArrayIterator<T, Predicate>::operator==(const FilteredArrayIterator& aOther) const noexcept{
    return (fTarget == aOther.fTarget) && (fStart == aOther.fStart); // Use double ampersands &&
}

template<typename T, typename Predicate>
FilteredArrayIterator<T, Predicate> FilteredArrayIterator<T, Predicate>::begin() const noexcept{
    FilteredArrayIterator temp = *this;
    temp.fStart = 0;
    return temp;
}
template<typename T, typename Predicate>
FilteredArrayIterator<T, Predicate> FilteredArrayIterator<T, Predicate>::end() const noexcept{
    FilteredArrayIterator temp = *this;
    temp.fStart = temp.fTarget->capacity() - 1;
    return temp;
}

