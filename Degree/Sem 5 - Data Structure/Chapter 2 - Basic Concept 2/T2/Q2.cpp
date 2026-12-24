/*
Implement a class named RetailItem that holds data about an item in a retail shop. The class
should have the following data members:
- Item id
- Description
- Units on hand
- Price per item

Write: 
- a non-default constructor that accepts arguments for each data member, 
- a function that accepts arguments to set the data member values 
- accessor functions for all data members
- a function that receives parameter to add to the units on hand
- a function that accepts a parameter to reduce the units on hand
- a function named TotalPrice() that will return the total price for the item
*/
#include <string>

class RetailItem{
private:
    int fId;
    std::string fDescription;
    int fUnit;
    float fPrice;

public: 
    // Constructor
    RetailItem (int aId, std::string& aDescription, int aUnit, float aPrice) noexcept : 
        fId(aId), fDescription(aDescription), fUnit(aUnit), fPrice(aPrice) {}

    // Getter
    int getId() const noexcept {return fId;}
    std::string getDescription() const noexcept {return fDescription;}
    int getUnit() const noexcept {return fUnit;}
    float getPrice() const noexcept {return fPrice;}

    // Setter
    void setValues ( int aId, const std::string& aDescription, int aUnit, float aPrice) noexcept {
        fId = aId;
        fDescription = aDescription;
        fUnit = aUnit;
        fPrice = aPrice;
    }
    void setId( int aId ) noexcept { fId = aId; }
    void setDescription( const std::string& aDescription) noexcept { fDescription = aDescription; }
    void setUnit( int aUnit ) noexcept { fUnit = aUnit; }
    void setPrice( float aPrice) noexcept { fPrice = aPrice; }

    // Functions
    void addUnit( int aQuantity ) noexcept { fUnit += aQuantity; }
    void removeUnit( int aQuantity ) noexcept { fUnit -= aQuantity; }
    float TotalPrice() const noexcept { return fUnit * fPrice; }
};