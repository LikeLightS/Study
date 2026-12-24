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
    MyLinkedList(): front(nullptr), back(nullptr){}

    void addFront(const T& newData){
        ListNode* newNode = new ListNode(newData);
        if(front == nullptr){
            front = newNode;
            back = newNode;
        } else{
            newNode->next = front;
            front = newNode;
        }
    }
    void addBack(const T& newData){
        ListNode* newNode = new ListNode(newData);
        if(back == nullptr){
            front = newNode;
            back = newNode;
        } else {
            back->next = newNode;
            back = newNode;
        }
    }

    void deleteFront(){
        if (front == nullptr){
            return;
        } else if (front == back) {
            delete front;
            front = nullptr;
            back = nullptr;
        } else {
            ListNode* temp = front;
            front = front->next;
            delete temp;
        }
    }
    void deleteBack(){
        if (back == nullptr){
            return;
        } else if (back == front){
            delete back;
            front = nullptr;
            back = nullptr;
        } else { // Loop starting from First to find the 2nd Last, then delete the Last.
            ListNode* current = front;
            while (current->next != back){
                current = current->next;
            }
            delete back;
            back = current;
            back->next = nullptr;
        }
    }
};