#include "DataWrapper.h"
#include <fstream>


DataWrapper::DataWrapper() : fSize(0), fData(nullptr){}
DataWrapper::~DataWrapper() { delete[] fData; }

bool DataWrapper::load(const std::string& aFileName){
    std::ifstream file("Data-1.txt");

    if (!file.is_open()){
        return false;
    }

    file >> fSize;
    delete[] fData;
    fData = new DataMap[fSize];

    for (size_t i = 0; i < fSize; i++){
        if (!(file >> fData[i])){
            delete[] fData;
            fData = nullptr;
            fSize = 0;
            return false;
        }
    }

    return true;
};

size_t DataWrapper::size() const noexcept{
    return fSize;
}

const DataMap& DataWrapper::operator[](size_t aIndex) const{
    return fData[aIndex];
}