template<class T>
class LinkedListIterator{
private:    
    using ListNode = ListNode<T>;

    const ListNode* list;
    const ListNode* index;

public:
    using Iterator = LinkedListIterator<T>;

    LinkedListIterator(const ListNode* aList): {}

    const T& operator*() const { 

    }

    Iterator& operator++(){

    }
    Iterator operator++(int){
        
    }

    bool operator == (const Iterator& aOther) const{
        
    }
    bool operator != (const Iterator& aOther) const{
        
    }

    Iterator begin() const{
        
    }
    Iterator end() const{
        
    }
};