#include<iostream>
#include<iomanip>
#include<string>
#include<cstring>
#include<fstream> // For file handling
#include "ioestudent.h"
#include "ioeadmin.h"

using namespace std;

int main() {
    ioeadmin a1;
    ioestudent s1;

    cout << "\n\n\n\n=====>>> WELCOME TO IOE ADMISSION <<<=====\n";
    cout << "\n\nLOGIN INFO:\n";
    cout << "What do you want to login as?\n1. Admin Login\n2. Student Login\n3. Exit\n";
    int choice;
    cout << "choice: ";
    cin >> choice;
    system("clear");

    if (choice == 3) {
        cout << "Thanks for using our Service!\n";
        return 0;
    } else if (choice != 1 && choice != 2) {
        cout << "Invalid choice.\nPlease try again.\n";
        return 0;
    } else if (choice == 1) {
        a1.admin();
        cout << "What do you want to do?\n1. Manage Ranks\n2. Students Details\n3. Logout\n";
        int adminChoice;
        cout << "choice: ";
        cin >> adminChoice;
        system("clear");
        switch (adminChoice) {
            case 1:
                a1.processApplications();
                a1.showCutoffs();
                break;
            case 2:
                a1.viewStatistics();
                break;
            case 3:
                a1.logout();
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } else if (choice == 2) {
        int studentChoice;
        cout << "Student Options:\n1. Fill Admission Form\n2. Check Admission Status\nChoice: ";
        cin >> studentChoice;

        switch (studentChoice) {
            case 1:
                s1.student();
             //   s1.college();
                break;
            case 2:
                s1.checkStatus();
                break;
            default:
                cout << "Invalid student option!\n";
        }
    }

    return 0;
}
//// My Test Code