#ifndef IOEADMIN_H
#define IOEADMIN_H

#include <sstream>
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <cstring>   // For strcmp
#include <cstdlib>   // For system() and exit()
#include <map>

using namespace std;

class ioeadmin {
private:
    char user[50];
    int pin;

public:
    void showCutoffs();
    void processApplications();
    void admin();
    bool allocateSeat(string college);
   bool saveSeat(string fileName, int rank);
    void viewStatistics();
    void logout();

};

#endif // IOEADMIN_H
