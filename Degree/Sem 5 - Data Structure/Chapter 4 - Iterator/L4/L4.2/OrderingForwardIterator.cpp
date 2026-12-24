#include "OrderingForwardIterator.h"

// Iterator must be default initializable
OrderingForwardIterator::OrderingForwardIterator( const DataWrapper* aCollection, Sorter aOrdering ) noexcept 
                                    : fCollection(aCollection), fOrdering(aOrdering), fIndex(0) {}

// Iterator must be const
const OrderingForwardIterator::value_type& OrderingForwardIterator::operator*() const noexcept{
    return fOrdering(*fCollection, fIndex);
}

OrderingForwardIterator::iterator& OrderingForwardIterator::operator++() noexcept{
    fIndex++;
    return *this;
}
OrderingForwardIterator::iterator OrderingForwardIterator::operator++(int) noexcept{
    OrderingForwardIterator temp = *this;
    ++(*this);
    return temp;
}

// Iterator must implement operator==. The operation != is synthesized.
bool OrderingForwardIterator::operator==( const iterator& aOther ) const noexcept{
    return fCollection == aOther.fCollection && fIndex == aOther.fIndex;
}

// Auxiliary methods not part of std::forward_iterator.
OrderingForwardIterator::iterator OrderingForwardIterator::begin() const noexcept{
    OrderingForwardIterator temp = *this;
    temp.fIndex = 0;
    return temp;
}
OrderingForwardIterator::iterator OrderingForwardIterator::end() const noexcept{
    OrderingForwardIterator temp = *this;
    temp.fIndex = fCollection ? fCollection->size() : 0;
    return temp;
}