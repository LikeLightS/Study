
// COS30008, Tutorial 12, 2024

#pragma once

#include <memory>
#include <cassert>
#include <iostream>

#include "Visitors.h"

template<typename T>
class BTree
{
public:
	using Node = std::unique_ptr<BTree>;

	// === Constructor with Key ===
	BTree(const T& aKey = T{}) noexcept : fKey(aKey) {}
	BTree(T&& aKey) noexcept : fKey(std::move(aKey)) {}
    
    ~BTree(){
		std::cout << "Delete " << fKey << std::endl;
    }

	template<typename... Args>
	static Node makeNode(Args&&... args){
		return std::make_unique<BTree>(std::forward<Args>(args)...);
	}

	// === Contructor with Object ===
	BTree(const BTree& aOther) : fKey(aOther.fKey){
		if ( aOther.fLeft ) { // copy non-empty subtree
			fLeft = std::move(makeNode(*aOther.fLeft));  // fLeft is pointer, use dereference.
		}

		if ( aOther.fRight ) { // copy non-empty subtree
			fRight = std::move(makeNode(*aOther.fRight));
		}
	}

	BTree& operator=(const BTree& aOther){
		if ( this != &aOther ){ // This check if they are the exact same pointer / objects
			this->~BTree();
			new (this) BTree(aOther);  // Calls the constructor
		}

		return *this;
	}

	BTree(BTree&& aOther) noexcept : BTree(){ // sets this = BTree().
		swap(aOther);  // Switch with the RValue because later will destroy itself.
	}

	BTree& operator=(BTree&& aOther) noexcept{
		if ( this != &aOther ){   // It may happen if TreeB = TreeA; TreeA = std::move(TreeB); Both points to the same ptr.
			swap(aOther);		 
		}

		return *this;
	}

	void swap(BTree& aOther) noexcept{ 
		std::swap(fKey, aOther.fKey);
		std::swap(fLeft, aOther.fLeft);
		std::swap(fRight, aOther.fRight);
	}

	const T& operator*() const noexcept{
		return fKey;
	}

	bool hasLeft() const noexcept{
		return fLeft ? true : false;
	}
	BTree& left() const{
		assert(fLeft); // Has fLeft
		return *fLeft;
	}

	bool hasRight() const noexcept{
		return fRight ? true : false;
	}
	BTree& right() const{
		assert(fRight); // Has fRight
		return *fRight;
	}

	void attachLeft(Node& aNode){ // transfers ownership from aNode to fLeft
		assert(!fLeft); // fLeft Empty
		fLeft = std::move(aNode);
	}

	void attachRight(Node& aNode){ // transfers ownership from aNode to fRight
		assert(!fRight); // Empty fRight
		fRight = std::move(aNode);
	}

	Node detachLeft(){ // transfers ownership from fLeft to return
		assert(fLeft); // fLeft Empty
		return std::move(fLeft);
	}

	Node detachRight(){ // transfers ownership from fRight to result
		assert(fRight); // fRight Empty
		return std::move(fRight);
	}
    


    bool leaf() const noexcept{ // Return whether it is leaf, where left/right is empty
        return !fLeft && !fRight;
    }
    
    size_t height() const noexcept{ // Recursive until reaches leaf, each loop add +1.
        size_t Result = 0;
        
        if (!leaf()){ 
            Result = std::max(
				fLeft ? fLeft->height() + 1 : 0,
				fRight ? fRight->height() + 1 : 0
			);
        }
        
        return Result;
    }

    const T& findMax() const noexcept{ // BTree right is the largest value. Recursive until the last fRight.
        return fRight ? fRight->findMax() : fKey;  // Shorter
		// if (fRight){
        //     return fRight->findMax();
        // }
        
        // return fKey;
    }

    const T& findMin() const noexcept{ // BTree left is the smallest value. Recursive until the last fLeft.
        if ( hasLeft() ){
            return left().findMin();
        }
        
        return **this;
    }
    

    void doDepthFirstSearch(const TreeVisitor<T>& aVisitor) const noexcept
    {
        aVisitor.preVisit(**this);
        
        if ( hasLeft() ){
            left().doDepthFirstSearch(aVisitor);
        }
        
        aVisitor.inVisit(**this);

        if ( hasRight() ){
            right().doDepthFirstSearch(aVisitor);
        }

        aVisitor.postVisit(**this);
    }

private:
	T fKey;
	Node fLeft;
	Node fRight;
};
