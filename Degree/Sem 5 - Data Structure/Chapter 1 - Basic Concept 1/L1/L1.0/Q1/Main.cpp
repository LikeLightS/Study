/*
Create a Temperature class that internally stores a temperature in degrees Kelvin. Create
functions named setTempKelvin , setTempFahrenheit , and setTempCelsius that take an
input temperature in the specified temperature scale, convert the temperature to Kelvin, and
store that temperature in the class member variable. Also, create functions that return the
stored temperature in degrees Kelvin, Fahrenheit, or Celsius.

Write a main function to test your class.
Use the equations shown next to convert between the three temperature scales.
Kelvin = Celsius + 273.15
Celsius = (5.0/9) * (Fahrenheit - 32)
*/

#include <iostream>

class Temperature {
private:
    float fKelvin;

public:
    Temperature ( float aKelvin = 0.0f ) noexcept : fKelvin(aKelvin) {};

    void setTempKelvin ( float aKelvin ) noexcept { fKelvin = aKelvin; }
    void setTempCelsius ( float aCelsius ) noexcept { fKelvin = aCelsius + 273.15; }
    void setTempFahrenheit ( float aFahrenheit ) noexcept { fKelvin = (5.0/9.0) * (aFahrenheit - 32) + 273.15; }

    float getTempKelvin () const noexcept { return fKelvin; };
    float getTempCelsius () const noexcept { return fKelvin - 273.15; };
    float getTempFahrenheit () const noexcept { return getTempCelsius() / (5.0/9.0) + 32;}
};

void displayValue(Temperature aTemp){
    std::cout << "Kelvin | Celsius | Fahrenheit" << std::endl;
    std::cout << aTemp.getTempKelvin() << " | " << aTemp.getTempCelsius() << " | " << aTemp.getTempFahrenheit() << std::endl << std::endl;
}

int main(){
    Temperature lFirst;

    lFirst.setTempKelvin(50);
    std::cout << "Setting temp to 50K." << std::endl;
    displayValue(lFirst);

    lFirst.setTempCelsius(50);
    std::cout << "Setting temp to 50C." << std::endl;
    displayValue(lFirst);

    lFirst.setTempFahrenheit(50);
    std::cout << "Setting temp to 50F." << std::endl;
    displayValue(lFirst);

    return 0;
} 

