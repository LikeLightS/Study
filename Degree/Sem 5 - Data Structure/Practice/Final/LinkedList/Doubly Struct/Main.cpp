#include <iostream>
// using namespace ListNode;

template <class T>
struct ListNode{
    T data;
    ListNode* next, * previous;

    ListNode(const T& newData) : data(newData), next(nullptr), previous(nullptr){}
    ListNode(const T&& newData) : data(std::move(newData)), next(nullptr), previous(nullptr){}
};

using NodePtr = ListNode<int>*;
using ListNode = ListNode<int>;

void addToBack(NodePtr& first, int value){
    ListNode* newNode = new ListNode(value);

    if (first == nullptr){
        first = newNode;
    } else {
        ListNode* current = first;
        while(current->next != nullptr){
            current = current->next;
        }
        current->next = newNode;
        newNode->previous = current;
    }
    
}
void addToFront(NodePtr& first, int value){
    ListNode* newNode = new ListNode(value);

    if (first == nullptr){
        first = newNode;
    } else {
        newNode -> next = first;
        first->previous = newNode;
        first = newNode;
    }
}
void removeBack(NodePtr& first){
    if (first == nullptr){   // 0 node
        return; 
    } else if (first->next == nullptr){  // Only 1 node
        delete first;
        first = nullptr;
    } else {
        ListNode* current = first;
        while(current->next != nullptr){
            current = current->next;
        }
        current->previous->next = nullptr;
        delete current;
    }    
}
void removeFront(NodePtr& first){
    if (first == nullptr){   // 0 node
        return; 
    } else if (first->next == nullptr){  // Only 1 node
        delete first;
        first = nullptr;
    } else {
        ListNode* oldFirst = first;
        first = first->next;
        first->previous = nullptr;
        delete oldFirst;
    }
}
void displayAll(NodePtr& first){
    if (first == nullptr){ return; }
    
    ListNode* current = first;
    size_t count = 1;
    while (current != nullptr){
        std::cout << "Value " << count++ << ": " << current->data << std::endl;
        current = current->next;
    }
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