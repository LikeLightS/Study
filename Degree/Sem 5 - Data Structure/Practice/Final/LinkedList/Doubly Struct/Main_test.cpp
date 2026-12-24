#include <iostream>
// using namespace ListNode;

template <class T>
struct ListNode{
    T data;
    ListNode* next, * previous;

    ListNode(const T& newData) : {}
    ListNode(const T&& newData) : {}
};

using NodePtr = ListNode<int>*;
using ListNode = ListNode<int>;

void addToBack(NodePtr& first, int value){

}
void addToFront(NodePtr& first, int value){

}

void removeBack(NodePtr& first){

}
void removeFront(NodePtr& first){
    
}

void displayAll(NodePtr& first){
    
}


int main(){
    // Calls the listnode function
    NodePtr first = nullptr;
    
    addToBack(first, 10);
    addToBack(first, 20);
    addToBack(first, 30);

    addToFront(first, 40);
    addToFront(first, 50);

    removeBack(first);
    removeFront(first);

    displayAll(first);
    
    return 0;
}