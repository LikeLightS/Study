
// COS30008, Tutorial 11, 2024

#pragma once

#include <cassert>
#include <stdexcept>

#include "DoublyLinkedList.h"

template<typename T>
class DoublyLinkedListIterator
{
public:
    using Iterator = DoublyLinkedListIterator<T>;
    using Node = typename DoublyLinkedList<T>::Node;

    enum class States
    {
        BEFORE, // Before HEAD nodes; where fCurrent == nullptr
        DATA,   // HEAD node until TAIL node; where fCurrent != nullptr
        AFTER   // After TAIL nodes; where fCurrent == nullptr
    };
    
    DoublyLinkedListIterator( const Node& aHead, const Node& aTail ) noexcept;
    
    const T& operator*() const noexcept;
    
    Iterator& operator++() noexcept;		// prefix
    Iterator operator++(int) noexcept;		// postfix
    
    Iterator& operator--() noexcept;		// prefix
    Iterator operator--(int) noexcept;		// postfix

    bool operator==( const Iterator& aOther ) const noexcept;
    bool operator!=( const Iterator& aOther ) const noexcept;
    
    Iterator begin() const noexcept;
    Iterator end() const noexcept;
    Iterator rbegin() const noexcept;
    Iterator rend() const noexcept;

private:
    Node fHead; // The first linked list node
    Node fTail; // The last linked list node
    Node fCurrent; // Current node
    States fState; // State of current node.
};

template<typename T>
DoublyLinkedListIterator<T>::DoublyLinkedListIterator( const Node& aHead, const Node& aTail ) noexcept
: fHead(aHead), fTail(aTail), fCurrent(aHead), fState(aHead ? States::DATA : States::AFTER){
    // When Head node not exist, it's an empty linked list.
    // Either Head & Tail points to nullptr OR another nodes.
    assert((aHead != nullptr && aTail != nullptr) || (aHead == nullptr && aTail == nullptr));
}
template<typename T>
const T& DoublyLinkedListIterator<T>::operator*() const noexcept{
    assert(fCurrent != nullptr && fState == States::DATA);
    return fCurrent->fData;
}


template<typename T>
typename DoublyLinkedListIterator<T>::Iterator& DoublyLinkedListIterator<T>::operator++() noexcept{
    switch(fState){
        case States::BEFORE:
            if (fHead != nullptr){  // On BEFORE head, proceed to head node.
                fCurrent = fHead;
                fState = States::DATA;
            } else {                // Empty linked list 
                fCurrent = nullptr; 
                fState = States::AFTER;
            }
            break;

        case States::DATA:
            if (fCurrent->fNext != nullptr){ // Move to next node
                fCurrent = fCurrent->fNext;
                fState = States::DATA;
            } else {                // Empty linked list 
                fCurrent = nullptr;
                fState = States::AFTER;
            }
            break;

        case States::AFTER:         // Cannnot proceed further
            break;
    }
    return *this;
}
template<typename T>
typename DoublyLinkedListIterator<T>::Iterator DoublyLinkedListIterator<T>::operator++(int) noexcept{
    Iterator temp = *this;
    ++(*this);
    return temp;
}


template<typename T>
typename DoublyLinkedListIterator<T>::Iterator& DoublyLinkedListIterator<T>::operator--() noexcept{
    switch (fState){
        case States::AFTER:
            if (fTail != nullptr){  // On AFTER tail, reverse to TAIL node.
                fCurrent = fTail;
                fState = States::DATA;
            } else {                // Empty linked list 
                fCurrent = nullptr;
                fState = States::BEFORE;
            }
            break;
        case States::DATA: {
            auto prevNode = fCurrent->fPrevious.lock();
            if(prevNode != nullptr){
                fCurrent = prevNode;
                fState = States::DATA;
            } else {                // Empty linked list 
                fCurrent = nullptr;
                fState = States::BEFORE;
            }
            break;
        }
        
        case States::BEFORE:        // Cannot reverse further
            break;
    }
    return *this;
}
template<typename T>
typename DoublyLinkedListIterator<T>::Iterator DoublyLinkedListIterator<T>::operator--(int) noexcept{
    Iterator temp = *this;
    --(*this);
    return temp;
}


template<typename T>
bool DoublyLinkedListIterator<T>::operator==( const Iterator& aOther ) const noexcept{
    return (fHead == aOther.fHead) &&
           (fTail == aOther.fTail) &&
           (fCurrent == aOther.fCurrent) &&
           (fState == aOther.fState);
}
template<typename T>
bool DoublyLinkedListIterator<T>::operator!=( const Iterator& aOther ) const noexcept{
    return !((*this) == aOther);
}


template<typename T>
typename DoublyLinkedListIterator<T>::Iterator DoublyLinkedListIterator<T>::begin() const noexcept{
    return Iterator(fHead, fTail);
}
template<typename T>
typename DoublyLinkedListIterator<T>::Iterator DoublyLinkedListIterator<T>::end() const noexcept{
    Iterator temp = *this;
    temp.fCurrent = nullptr;
    temp.fState = States::AFTER;
    return temp;
}

template<typename T>
typename DoublyLinkedListIterator<T>::Iterator DoublyLinkedListIterator<T>::rbegin() const noexcept{
    Iterator temp(fHead, fTail);
    if (fTail != nullptr){
        temp.fCurrent = fTail;
        temp.fState = States::DATA;
    } else {
        temp.fCurrent = nullptr;
        temp.fState = States::BEFORE;
    }
    return temp;
}
template<typename T>
typename DoublyLinkedListIterator<T>::Iterator DoublyLinkedListIterator<T>::rend() const noexcept{
    Iterator temp = *this;
    temp.fCurrent = nullptr;
    temp.fState = States::BEFORE;
    return temp;
}