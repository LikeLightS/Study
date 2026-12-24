
// COS30008, Tutorial 6, 2025

#pragma once

#include <cstdint>
#include <ostream>
#include <cassert>

template<typename T>
class ArraySorter
{
public:
    
    ArraySorter( const T aArray[] = nullptr, size_t aSize = 0 ) noexcept;
    
    virtual ~ArraySorter() noexcept;
    
    size_t size() const noexcept;
    size_t swapCount() const noexcept;
    
    void swap( T& aLeft, T& aRight ) noexcept;

    T& operator[]( size_t aIndex ) const noexcept;
    
    virtual void sort( bool aDoLog = false, std::ostream& aOStream = std::cout ) noexcept;
    
    friend std::ostream& operator<<( std::ostream& aOStream, const ArraySorter& aSorter ){
        aOStream << "[";
        if (aSorter.size() > 0) {
            aOStream << aSorter[0];
            for (size_t i = 1; i < aSorter.size(); ++i) {
                aOStream << ", " << aSorter[i];
            }
        }
        aOStream << "]";
        return aOStream;
    }
    
private:
    
    T* fElements;
    size_t fSize;
    size_t fSwapCount;
};



template<typename T>
ArraySorter<T>::ArraySorter(const T aArray[], size_t aSize) noexcept
: fElements(nullptr), fSize(aSize), fSwapCount(0){
    if (aArray && aSize > 0){
        fElements = new T[fSize];
        for (size_t i = 0; i < fSize; i++){
            fElements[i] = aArray[i];
        }
    } else {
        fSize = 0;
    }
}

template<typename T>
ArraySorter<T>::~ArraySorter() noexcept{
    delete[] fElements;
}

template<typename T>
size_t ArraySorter<T>::size() const noexcept{
    return fSize;
}

template<typename T>
size_t ArraySorter<T>::swapCount() const noexcept{
    return fSwapCount;
}

template<typename T>
void ArraySorter<T>::swap( T& aLeft, T& aRight ) noexcept{
    T temp = aLeft;
    aLeft = aRight;
    aRight = temp;
    ++fSwapCount;
}

template<typename T>
T& ArraySorter<T>::operator[]( size_t aIndex ) const noexcept{
    return fElements[aIndex];
}

template<typename T>
void ArraySorter<T>::sort( bool aPrintIntermitted, std::ostream& aOStream) noexcept{
    fSwapCount = 0;
}
