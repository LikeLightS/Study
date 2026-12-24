
// COS30008, Tutorial 11, 2022

#pragma once

#include <stdexcept>
#include <algorithm>

template<typename T>
class BTree
{
private:
    T fKey;                                         // T() for empty BTree
    BTree<T>* fLeft;
    BTree<T>* fRight;
    
    BTree();                                        // sentinel constructor

    // tree manipulator auxiliaries
    void attach( BTree<T>** aNode, const BTree<T>& aBTree );
    const BTree<T>& detach( BTree<T>** aNode );

public:
    static BTree<T> NIL;                          	// Empty BTree
    
    BTree( const T& aKey );                         // BTree leaf
    BTree( T&& aKey );                              // BTree leaf

    BTree( const BTree& aOtherBTree );              // copy constructor
    BTree( BTree&& aOtherBTree );                   // move constructor
    
    virtual ~BTree();                               // destructor
    
    BTree& operator=( const BTree& aOtherBTree );   // copy assignment operator
    BTree& operator=( BTree&& aOtherBTree );        // move assignment operator
    
# ifdef HasCopySemantics
    virtual BTree* clone() const;                   // clone a tree
#endif
    
    bool empty() const;                             // is tree empty
    const T& operator*() const;                     // get key (node value)
    
    const BTree& left() const;
    const BTree& right() const;
    
    // tree manipulators
    void attachLeft( const BTree<T>& aBTree );
    void attachRight( const BTree<T>& aBTree );
    const BTree& detachLeft();
    const BTree& detachRight();
};

template<class T>
BTree<T> BTree<T>::NIL;

#ifdef HasCopySemantics
template<typename T>
BTree<T>* BTree<T>::clone() const {
    if (empty()) {
        return this;
    }
    return new BTree<T>(*this); // Triggers copy constructor to perform a deep copy
}
#endif


// ===== Tree Manipulator =====
// Function: Attach aBTree to aNode. (Think about the aBTree as 2 prongs with node at the end.)
template<class T> 
void BTree<T>::attach( BTree<T>** aNode, const BTree<T>& aBTree ){
    if (empty()) throw std::domain_error("Cannot attach to empty tree.");

    if (*aNode != &NIL) delete *aNode;  // Delete child if exist

    if (aBTree.empty()) *aNode = &NIL;  // Attach an empty tree.

    else *aNode = aBTree.clone();       // Attach tree.
} // It receive the pointer of fLeft/fRight from *this object.
  // Because fLeft = BTree<T>*, passing it as pointer becomes BTree<T>**.

// Function: Detach and return a Tree from aNode
template<class T>
const BTree<T>& BTree<T>::detach( BTree<T>** aNode ){
    if (empty()) throw std::domain_error("Cannot detach from an empty BTree.");

    if (*aNode == &NIL) return NIL;  // Empty: nothing to delete

    BTree<T>& detachedTree = **aNode; // Return the detached tree
    *aNode = &NIL;
    return detachedTree;
}



// ===== Constructor =====
// Default
template<class T>
BTree<T>::BTree(): fKey(T()), fLeft(&NIL), fRight(&NIL){}

// Leaf (Passing key)
template<class T>
BTree<T>::BTree( const T& aKey ): fKey(aKey), fLeft(&NIL), fRight(&NIL){}
template<class T>
BTree<T>::BTree( T&& aKey ):fKey(std::move(aKey)), fLeft(&NIL), fRight(&NIL){}

// Copy (Passing Tree)
template<class T>
BTree<T>::BTree( const BTree& aOtherBTree )
: fKey(aOtherBTree.fKey), 
  fLeft(aOtherBTree.fLeft != &NIL ? aOtherBTree.fLeft->clone() : &NIL), 
  fRight(aOtherBTree.fRight != &NIL ? aOtherBTree.fRight->clone() : &NIL)
{} // copy the whole tree so when aOtherBTree is destructed, the fLeft/fRight pointer still points to a tree.
   // else it will cause double-freeing pointer crash.

// Move (Passing Tree)
template<class T>
BTree<T>::BTree( BTree&& aOtherBTree )
: fKey(std::move(aOtherBTree.fKey)), 
  fLeft(std::move(aOtherBTree.fLeft)), 
  fRight(std::move(aOtherBTree.fRight))
{
    aOtherBTree.fLeft = &NIL;
    aOtherBTree.fRight = &NIL;
} // Steal the pointer, the other points to NOTHING, else same issue as the above.


// Destructor
template<class T>
BTree<T>::~BTree(){
    if (fLeft != &NIL){ delete fLeft; }
    if (fRight != &NIL){ delete fRight; }
}


// ===== Operator =====
// Function: Replace current Tree's l/r with aOtherBTree l/r
template<class T> // Replace current Tree with aOtherBTree (Deep Copy)
BTree<T>& BTree<T>::operator=( const BTree& aOtherBTree ){
    if (this == &aOtherBTree) { return *this; }

    if (fLeft != &NIL) delete fLeft;
    if (fRight != &NIL) delete fRight;      // Deletes the pointer

    fKey = aOtherBTree.fKey;
    fLeft = (aOtherBTree.fLeft != &NIL) ? aOtherBTree.fLeft->clone() : &NIL;
    fRight = (aOtherBTree.fRight != &NIL) ? aOtherBTree.fRight->clone() : &NIL; 

    return *this;
}  // Create a copy of the Left/Right Tree using clone()

// Function: Steals aOtherBTree l/r to Tree's l/r
template<class T> // Replace current Tree with aOtherBTree (Steal pointer)
BTree<T>& BTree<T>::operator=( BTree&& aOtherBTree ){
    if (this == &aOtherBTree) { return *this; }

    if (fLeft != &NIL) delete fLeft;
    if (fRight != &NIL) delete fRight;      // Deletes the pointer

    fKey = std::move(aOtherBTree.fKey);
    fLeft = aOtherBTree.fLeft;
    fRight = aOtherBTree.fRight;

    aOtherBTree.fLeft = &NIL;
    aOtherBTree.fRight = &NIL;

    return *this;
}


// ===== Helper =====
template<class T>
bool BTree<T>:: empty() const{ return this == &NIL; }
template<class T>
const T& BTree<T>::operator*() const{
    if (empty()) throw std::domain_error("Cannot dereference NIL.");
    return fKey;
}

template<class T>
const BTree<T>& BTree<T>::left() const{ return *fLeft; }
template<class T>
const BTree<T>& BTree<T>::right() const{ return *fRight; }
    
// ===== Tree Manipulators =====
template<class T>
void BTree<T>::attachLeft( const BTree<T>& aBTree ){ attach(&fLeft, aBTree); }
template<class T>
void BTree<T>::attachRight( const BTree<T>& aBTree ){ attach(&fRight, aBTree); }

template<class T>
const BTree<T>& BTree<T>::detachLeft(){
    return detach(&fLeft);
}
template<class T>
const BTree<T>& BTree<T>::detachRight(){
    return detach(&fRight);
}