template<class T>
class LinkedListIterator{
private:    
    using ListNode = ListNode<T>;

    const ListNode* list;
    const ListNode* index;

public:
    using Iterator = LinkedListIterator<T>;

    LinkedListIterator(const ListNode* aList): list(aList), index(aList){}

    const T& operator*() const { return index->data; }

    Iterator& operator++(){
        if (index != nullptr) index = index->next;
        return *this;
    }
    Iterator operator++(int){
        Iterator temp = *this;
        ++(*this);
        return temp;
    }

    bool operator == (const Iterator& aOther) const{
        return (list == aOther.list) && (index == aOther.index);
    }
    bool operator != (const Iterator& aOther) const{
        return !(*this == aOther);
    }

    Iterator begin() const{
        Iterator temp = *this;
        temp.index = list;
        return temp;
    }
    Iterator end() const{
        Iterator temp = *this;
        temp.index = nullptr;
        return temp;
    }
};