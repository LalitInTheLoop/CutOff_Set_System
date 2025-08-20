#ifndef IOESTUDENT_H
#define IOESTUDENT_H

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib> // For system()
#include <algorithm>
#include "checkFunction.h"
#include "college.h"

using namespace std;

class ioestudent {
private:
    char name[50];
    char address[50];
   // long int phone;
    long  int rank;

public:
    bool admissionSearch(string fileName,int givenRank);
    void student();
    bool rankExistsInCollege(const string& collegeFile, int rank);
    void checkStatus();
};

#endif // IOESTUDENT_H
