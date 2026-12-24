
// COS30008, Problem Set 4, 2026

#pragma once

#include <cstdint>
#include "DoublyLinkedList.h"
#include "DoublyLinkedListIterator.h"

template<typename T>
class List
{
private:
    using node = typename DoublyLinkedList<T>::node;
    
    node fHead;
    node fTail;
    size_t fSize;
    
public:

    using iterator = DoublyLinkedListIterator<T>;

    List() noexcept: fHead(nullptr), fTail(nullptr), fSize(0){}
	~List(){ 
        while (fTail){
            node lPrevious = fTail->previous.lock();
            fTail = lPrevious;
            if (fTail){
                fTail->next.reset();
            }
        }
    }

    // copy semantics
    List( const List& aOther ): fHead(nullptr), fTail(nullptr), fSize(0){
        node current = aOther.fHead;
        while (current != nullptr) {
            push_back(current->data);
            current = current->next;
        }
    }
    List& operator=( const List& aOther ){
        if (this != &aOther) {
            while (fTail){
                node lPrevious = fTail->previous.lock();
                fTail = lPrevious;
                if (fTail){
                    fTail->next.reset();
                }
            }
            
            fHead.reset();
            fSize = 0;

            for (const auto& item : aOther){
                push_back(item);
            }
        }
        return *this;
    }

    // move semantics
    List( List&& aOther ) noexcept
    : fHead(std::move(aOther.fHead)), fTail(std::move(aOther.fTail)), fSize(std::move(aOther.fSize)){
        aOther.fHead.reset();
        aOther.fTail.reset();
        aOther.fSize = 0;
    }
    List& operator=( List&& aOther ) noexcept{
        if ( this != &aOther ) {
            while (fTail) {
                node lPrevious = fTail->previous.lock();
                fTail = lPrevious;
                if (fTail) {
                    fTail->next.reset();
                }
            }
            
            swap(aOther);

            aOther.fHead.reset();
            aOther.fTail.reset();
            aOther.fSize = 0;
        }
        return *this;
    }
    void swap( List& aOther ) noexcept{
        std::swap(fHead, aOther.fHead);
        std::swap(fTail, aOther.fTail);
        std::swap(fSize, aOther.fSize);
    }

    // basic operations
    size_t size() const noexcept{ return fSize; }
    
    template<typename U>
    void push_front( U&& aData ){
        node newNode = DoublyLinkedList<T>::makeNode(std::forward<U>(aData));

        if (!fHead){
            fHead = newNode;
            fTail = newNode;
        } else {
            newNode->next = fHead;
            fHead->previous = newNode;
            fHead = newNode;
        }
        
        fSize++;
    }
    
    template<typename U>
    void push_back( U&& aData ){
        node newNode = DoublyLinkedList<T>::makeNode(std::forward<U>(aData));

        if (!fHead){
            fHead = newNode;
            fTail = newNode;
        } else {
            newNode->previous = fTail;
            fTail->next = newNode;
            fTail = newNode;
        }
        
        fSize++;
    }
    
    void remove( const T& aElement ) noexcept{
        node current = fHead;

        while (current){
            if (current->data == aElement){
                if (current == fHead){
                    fHead = current->next;
                }
                if (current == fTail){
                    fTail = current->previous.lock();
                }

                current->isolate();
                fSize--;
                break;
            }
            current = current->next;
        }
    }
    
    const T& operator[]( size_t aIndex ) const{
        if (aIndex >= fSize) throw std::out_of_range("Index is out of bound.");

        node current = fHead;
        for (size_t i = 0; i < aIndex; i++){
            current = current->next;
        }
        return current->data;
    }
    
    // iterator interface
    iterator begin() const noexcept{
        return iterator(fHead, fTail);
    }
    iterator end() const noexcept{
        return begin().end();
    }
    iterator rbegin() const noexcept{
        return begin().rbegin();
    }
    iterator rend() const noexcept{
        return begin().rend();
    }
};
