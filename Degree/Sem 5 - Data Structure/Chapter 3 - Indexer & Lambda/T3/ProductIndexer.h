#pragma once
#include "Product.h"
#include <cstddef>

class ProductIndexer
{
private:
    const Product* fList;
    size_t fSize;
    
public:
    ProductIndexer(const Product aList[], size_t aSize);
    //indexer to retrieve a Room object using the index of the array

    const Product& operator[](size_t aIndex) const;
    const Product& operator[](const std::string& aKey) const;
};