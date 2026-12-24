#include "ProductIndexer.h"
#include <cassert>

ProductIndexer::ProductIndexer(const Product aList[], size_t aSize) : fList(aList), fSize(aSize){} 


const Product& ProductIndexer::operator[](size_t aIndex) const{
    if (aIndex >= fSize){
        assert("Out of bound!");
    }
    return fList[aIndex];
};
const Product& ProductIndexer::operator[](const std::string& aKey) const{
    for (size_t i=0; i < fSize; i++){
        if (fList->getProductId() == aKey){
            return (*this)[i];
        }
    }
    assert("Invalid Key!");
    return fList[0];
};