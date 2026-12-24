
// COS30008, Tutorial 11, 2024

#pragma once

#include <memory>
#include <algorithm>
#include <utility>

template<typename T>
class DoublyLinkedList
{
public:

    using Node = std::shared_ptr<DoublyLinkedList<T>>;
    using Next = std::shared_ptr<DoublyLinkedList<T>>;
    using Previous = std::weak_ptr<DoublyLinkedList<T>>;

    T fData;
    Node fNext;
    Previous fPrevious;

    // factory method for list nodes
    template<typename... Args>
    static Node makeNode( Args&&... args );
    
    DoublyLinkedList( const T& aData ) noexcept;
    
    DoublyLinkedList( T&& aData ) noexcept;
    
    void isolate() noexcept;

    void swap( DoublyLinkedList& aOther ) noexcept;
};


template<typename T>
template<typename... Args>
DoublyLinkedList<T>::Node DoublyLinkedList<T>::makeNode( Args&&... args ){
    return std::make_shared<DoublyLinkedList<T>>(std::forward<Args>(args)...);
}


// === Constructor ===
template<typename T>
DoublyLinkedList<T>::DoublyLinkedList( const T& aData ) noexcept
: fData(aData), fNext(nullptr), fPrevious(){}
    
// RValue copy
template<typename T> 
DoublyLinkedList<T>::DoublyLinkedList( T&& aData ) noexcept
: fData(std::move(aData)), fNext(nullptr), fPrevious(){}


// === Member Function ===
// Isolate self - Unlink current node from neighbour and bridge surrounding nodes.
template<typename T>
void DoublyLinkedList<T>::isolate() noexcept{
    auto prevNode = fPrevious.lock(); // Lock weak_ptr to get shared_ptr 

    // 1. If prev node exist, point it's fNext to "this" fNext
    if (prevNode){ prevNode->fNext = fNext; }

    // 2. if next node exist, point it's fPrev to "this" fPrev
    if (fNext){ fNext->fPrevious = fPrevious; }

    // 3. Clear this node
    fNext.reset();
    fPrevious.reset();
}

// Swap a nodes content
template<typename T>
void DoublyLinkedList<T>::swap( DoublyLinkedList& aOther ) noexcept{
    std::swap(fNext, aOther.fNext);
    std::swap(fPrevious, aOther.fPrevious);
    std::swap(fData, aOther.fData);
}
