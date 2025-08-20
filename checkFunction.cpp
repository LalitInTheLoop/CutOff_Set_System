#include "checkFunction.h"
#include <iostream>
#include <fstream>
using namespace std;

bool Check::checkEligibility(string Name, string district, string myRank) {
   //   cout<<"Checking eligibility" <<endl;
    ifstream file("checkdata.txt");
    if (!file) {
        cout << "Error: Cannot open file checkData.txt" << endl;
        return false;
    }
    // cout<<"Checking eligibility" <<endl;
    string line;
    string givenLine = Name + "," + district + "," + myRank;

    while (getline(file, line)) {
        if (line == givenLine) {
            return true; // Eligibility confirmed
        }
    }
 // cout<<"Checking eligibility" <<endl;
    file.close();
   //   cout<<"Checking eligibility" <<endl;
    return false; // Not eligible
}
