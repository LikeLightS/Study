#include "SortablePair.h"

std::ostream& operator<<( std::ostream& aOStream, const SortablePair<size_t, int>& aPair ) {
    aOStream << "(" << aPair.first() << ", " << aPair.second() << ")";
    return aOStream;
}