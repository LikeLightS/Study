#include "Product.h"

Product::Product(): fId("P101"), fDesc("Unknown") {}

Product::Product(const std::string& aId, const std::string& aDesc): fId(aId), fDesc(aDesc) {}
    
const std::string Product::getProductId() const{ return fId; }