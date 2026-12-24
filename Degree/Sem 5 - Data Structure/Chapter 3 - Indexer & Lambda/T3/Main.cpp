#include <iostream>
#include "Product.h"
#include "ProductIndexer.h"

int main()
{
    Product products[] = {
        Product("P101", "Keyboard"),
        Product("P102", "Mouse"),
        Product("P103", "Monitor")
    };
    size_t count = sizeof(products) / sizeof(products[0]);

    ProductIndexer indexer(products, count);

    // Test 1: Accessing by numeric index
    std::cout << "Index 0 ID: " << indexer[0].getProductId() << std::endl;
    std::cout << "Index 2 ID: " << indexer[2].getProductId() << std::endl;

    // Test 2: Accessing by string key
    try {
        const Product& p = indexer["P102"];
        std::cout << "Found product via key P102 with ID: " << p.getProductId() << std::endl;
    } 
    catch (const std::out_of_range& e) {
        std::cerr << e.what() << std::endl;
    }

    // Test 3: Handling missing key
    try {
        const Product& p = indexer["P999"];
        std::cout << "Found product: " << p.getProductId() << std::endl;
    } 
    catch (const std::out_of_range& e) {
        std::cout << "Caught expected exception: " << e.what() << std::endl;
    }

    return 0;
}