
// COS30008: Tutorial 8, 2025

#pragma once

#include <optional>
#include <cassert>

template<typename T>
class DynamicStack
{
public:
    
    DynamicStack() noexcept: fElements{new T[1]}, fStackPointer(0), fCurrentSize(1){}
    ~DynamicStack() noexcept{ delete[] fElements;}

    DynamicStack( const DynamicStack& aOther ) = delete;
    DynamicStack operator=( const DynamicStack& aOther ) = delete;
    
    size_t size() const noexcept{ return fStackPointer; }
    
    std::optional<T> top() const noexcept{
        if (!fElements.isEmpty()){
            return fElements[fStackPointer - 1];
        } else {
            throw std::underflow_error("Stack is empty.")
        }
    }
    void push( const T& aValue ) noexcept{
        ensure_capacity();
        fElements[fStackPointer++] = aValue;
    }
    void pop() noexcept{
        if (fStackPointer > 0) {
            fStackPointer--;
            adjust_capacity();
        }
    }
    
private:
    T* fElements;
    size_t fStackPointer;
    size_t fCurrentSize;
    
    void resize( size_t aNewSize ){
        T* newElements = new T[aNewSize];
        for (size_t i = 0; i < fStackPointer; ++i) {
            newElements[i] = fElements[i];
        }
        delete[] fElements;
        fElements = newElements;
        fCurrentSize = aNewSize;
    }
    void ensure_capacity(){
        if (fStackPointer == fCurrentSize) {
            resize(fCurrentSize * 2);
        }
    }
    void adjust_capacity(){
        if (fCurrentSize > 1 && (fStackPointer * 4 <= fCurrentSize)) {
            resize(fCurrentSize / 2);
        }
    }
};
