#include "SimpleForwardIterator.h"

SimpleForwardIterator::SimpleForwardIterator( const DataWrapper* aCollection ) noexcept: fCollection(aCollection), fIndex(0){};

// Iterator must be const
const SimpleForwardIterator::value_type& SimpleForwardIterator::operator*() const noexcept{
    return (*fCollection)[fIndex];
}

SimpleForwardIterator::iterator& SimpleForwardIterator::operator++() noexcept{
    fIndex++;
    return *this;
}
SimpleForwardIterator::iterator SimpleForwardIterator::operator++(int) noexcept{
    SimpleForwardIterator temp = *this;
    ++(*this);
    return temp;
}

bool SimpleForwardIterator::operator==( const iterator& aOther ) const noexcept{
    return fCollection == aOther.fCollection && fIndex == aOther.fIndex;
};

// Auxiliary methods not part of std::forward_iterator.
SimpleForwardIterator::iterator SimpleForwardIterator::begin() const noexcept{
    SimpleForwardIterator temp = *this;
    temp.fIndex = 0;
    return temp;
}
SimpleForwardIterator::iterator SimpleForwardIterator::end() const noexcept{
    SimpleForwardIterator temp = *this;
    temp.fIndex = fCollection ? fCollection->size() : 0;
    return temp;
}