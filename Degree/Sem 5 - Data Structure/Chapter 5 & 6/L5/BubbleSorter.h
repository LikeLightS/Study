
// COS30008, Tutorial 6, 2025

#pragma once

#include "ArraySorter.h"

template<typename T, typename Order = std::greater<T>>
class BubbleSorter : public ArraySorter<T>
{
private:
    
    Order fOrderFtn;
    
public:
    
    BubbleSorter( const T aArray[] = nullptr, size_t aSize = 0 ) noexcept 
    : ArraySorter<T>(aArray, aSize), fOrderFtn(Order()){}

    void sort( bool aDoLog = false, std::ostream& aOStream = std::cout ) noexcept override{
        ArraySorter<T>::sort(aDoLog, aOStream);

        size_t n = this->size();
        if (n < 2){ return; }

        for (size_t i = 1; i < n; ++i) {
            bool swapped = false;

            for (size_t j = 0; j < n - i; ++j){
                if (fOrderFtn((*this)[j + 1], (*this)[j]))
                {
                    this->swap((*this)[j], (*this)[j + 1]);
                    swapped = true;
                }
            }

            if (aDoLog) { aOStream << *this << "\n"; }

            if (!swapped) { break; }
        }
    }
};
