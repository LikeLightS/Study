#pragma once

class Mark{
private:
    double fTest;
    double fExam;

public:
    Mark(double aTest, double aExam);

    double getTest() const;
    double getExam() const;
};