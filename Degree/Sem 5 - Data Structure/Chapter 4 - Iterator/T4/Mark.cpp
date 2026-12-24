#include "Mark.h"

Mark::Mark(double aTest, double aExam) : fTest(aTest), fExam(aExam) {}

double Mark::getTest() const{
    return fTest;
}
double Mark::getExam() const{
    return fExam;
}
