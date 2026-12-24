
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
    void attach( BTree<T>** aNode, const BTree<T>& aBTree ){

    }
    const BTree<T>& detach( BTree<T>** aNode ){

    }

public:
    static BTree<T> NIL;                          	// Empty BTree
    
    // BTree leaf
    BTree( const T& aKey ): {}
    BTree( T&& aKey ): {}

    // Copy/Move constructor
    BTree( const BTree& aOtherBTree ) : {}
    BTree( BTree&& aOtherBTree ): {

    }

    
    virtual ~BTree(){

    }
    
    BTree& operator=( const BTree& aOtherBTree ){

    }
    BTree& operator=( BTree&& aOtherBTree ){

    }
    
# ifdef HasCopySemantics
    virtual BTree* clone() const;                   // clone a tree
#endif
    
    bool empty() const{

    }
    const T& operator*() const{

    }
    
    const BTree& left() const{

    }
    const BTree& right() const{

    }
    
    // tree manipulators
    void attachLeft( const BTree<T>& aBTree ){

    }
    void attachRight( const BTree<T>& aBTree ){

    }
    const BTree& detachLeft(){

    }
    const BTree& detachRight(){

    }
};