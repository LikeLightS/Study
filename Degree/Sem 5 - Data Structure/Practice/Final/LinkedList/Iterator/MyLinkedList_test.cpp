template<class T>
struct ListNode{
    T data;
    ListNode* next;

    ListNode(const T& newData): data(newData), next(nullptr) {}
    ListNode(T&& newData): data(std::move(newData)), next(nullptr) {}
};

template<class T>
class MyLinkedList{
private:
    using ListNode = ListNode<T>;

    ListNode* front;
    ListNode* back;

public:
    MyLinkedList(): {}

    void addFront(const T& newData){
        
    }
    void addBack(const T& newData){
        
    }

    void deleteFront(){
        
    }
    void deleteBack(){
        
    }
};