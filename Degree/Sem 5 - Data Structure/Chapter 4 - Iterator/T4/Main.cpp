#include "Mark.h"
#include "MarkIterator.h"
#include <iostream>

int main() {
    Mark m1(10, 20);
    Mark m2(30, 40);
    Mark mArray[] = { m1, m2 };
    
    MarkIterator itr(mArray, 2);

    // 1. Test traversing and dereferencing (*itr)
    std::cout << "--- Array Traversal ---" << std::endl;
    MarkIterator it = itr.begin();
    
    for (int i = 0; i < 2; ++i) {
        const Mark& current = *it;
        std::cout << "Item " << i << ": Test = " << current.getTest() 
                  << ", Exam = " << current.getExam() << std::endl;
        it++; // Test postfix ++
    }

    // 2. Test operator== (comparing iterator's current element against a Mark object)
    std::cout << "\n--- Operator== Test ---" << std::endl;
    MarkIterator startItr = itr.begin();
    
    std::cout << "Is current equal to m1? " << (startItr == m1 ? "Yes" : "No") << std::endl;
    std::cout << "Is current equal to m2? " << (startItr == m2 ? "Yes" : "No") << std::endl;

    return 0;
}