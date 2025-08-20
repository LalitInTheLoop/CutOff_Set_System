#include "ioeadmin.h"


using namespace std;

const string colleges[4] = {"pulchowk", "thapathali", "paschimanchal", "purwanchal"};
const string faculties[3] = {"computer", "civil", "mechanical"};
const string modes[2] = {"scholarship", "fullfee"};

map<string, int> seatCount; // Key = college_faculty_mode

bool ioeadmin::saveSeat(string fileName, int rank) {
  //  cout << "Saving seat for rank " << rank << " in file: " << fileName << endl;
    ofstream fout(fileName, ios::out | ios::app);
    if (!fout) {
        cerr << "Failed to open file: " << fileName << endl;
        return false;
    }
    fout << rank << endl; // Placeholder for seat count
    fout.close();
    return true;
}


bool ioeadmin::allocateSeat(string college) {
    cout << "Allocating seats for " << college << "...\n";
    int a[3] = {0}, b[3] = {0};
    ioeadmin adminObj; // Create an instance to call saveSeat
    ifstream fin(college + "_applicants.txt");
    if (!fin) {
        cerr << "No application file found for " << college << ". Skipping...\n";
        return false;
    }

    vector<string> key={college + "_" + faculties[0] + "_" + modes[0],
                        college + "_" + faculties[0] + "_" + modes[1],
                        college + "_" + faculties[1] + "_" + modes[0],
                        college + "_" + faculties[1] + "_" + modes[1],
                        college + "_" + faculties[2] + "_" + modes[0],
                        college + "_" + faculties[2] + "_" + modes[1],
                        college + "_rejected"};
   
    for (int j=0; j<6; j++){
        remove((key[j]+".txt").c_str());
    }


    string line;
    while (getline(fin, line)) {
        stringstream ss(line);
        string token;
        vector<int> data;

        while (getline(ss, token, ',')) {
            data.push_back(stoi(token));
        }

        if (data.size() != 9) {
            cerr << "Invalid line format: " << line << endl;
            continue;
        }

        int rank = data[0];
        vector<int> faculty;
        vector<int> type;

        // Start from index 1 to 8
        for (int i = 1; i < 9; i++) {
            if (i % 2 == 1) {
                faculty.push_back(data[i]);  // 2nd, 4th, 6th, 8th (index 1,3,5,7)
            } else {
                type.push_back(data[i]);     // 3rd, 5th, 7th, 9th (index 2,4,6,8)
            }
        }

        // data read of a line is compeleted
        for (int i = 0; i < 3; i++ ) {
            if (faculty[i]==1) {
                if (type[i]==1 && a[0] < 3){
                    if(adminObj.saveSeat(key[0]+".txt", rank)==true){
                        a[0]++;
                        break;
                    }
                }
                else if(type[i]==1 && b[0] < 7){
                    if(adminObj.saveSeat(key[1]+".txt", rank)==true){
                        b[0]++;
                        break;
                    }
                } 
            } else if (faculty[i]==2) {
                if (type[i]==1 && a[1] < 3){
                    if(adminObj.saveSeat(key[2]+".txt", rank)==true){
                        a[1]++;
                        break;
                    }
                }
                else if(type[i]==1 && b[1] < 7){
                    if(adminObj.saveSeat(key[3]+".txt", rank)==true){
                        b[1]++;
                        break;
                    }
                } 
            } else if (faculty[i]==3) {
                if (type[i]==1 && a[2] < 3){
                    if(adminObj.saveSeat(key[4]+".txt", rank)==true){
                        a[2]++;
                        break;
                    }
                }
                else if(type[i]==1 && b[2] < 7){
                    if(adminObj.saveSeat(key[5]+".txt", rank)==true){
                        b[2]++;
                        break;
                    }
                }
            } 
            else {
                adminObj.saveSeat(key[6]+".txt", rank);
                continue;
            }
        }
    }

    fin.close();
    return false;
}
void ioeadmin::processApplications() {
    cout << "Processing applications...\n";

    const string colleges[4] = {"pulchowk", "thapathali", "paschimanchal", "purwanchal"};
    const string faculties[3] = {"computer", "civil", "mechanical"};
    const string modes[2] = {"scholarship", "fullfee"};
    cout << "Processing applications...\n";
    bool allProcessed = true;

    for (const string& college : colleges) {
        allProcessed = allocateSeat(college);
    }
}

void ioeadmin::admin() {
    cout << "ADMIN LOGIN:\n\nEnter your details:\n";
    cout << "username: ";
    cin >> user;
    cout << "password: ";
    cin >> pin;
    system("clear");  // Use "clear" for Windows (not "clear")

 //ofstream adminlog("admin_log.txt", ios::app);
    if (strcmp(user, "admin") == 0 && pin == 1234) {
        cout << "Login successful!\nWelcome, Admin!\nYou can now manage the admission process.\n";
       // void processApplications();
    } else {
        cout << "Invalid username or password.\n";
        return;
    }
}     

void ioeadmin::showCutoffs() {
    cout << "Cutoffs:\n";

    for (int i = 0; i < 4; ++i) {
    char apply;
    cout << "\nDo you want to apply to " << colleges[i] << " campus? (y/n): ";
    cin >> apply;

    if (apply == 'n' || apply == 'N') continue;
    for (const string& faculty : faculties) {
            for (const string& mode : modes) {
                string filename = colleges[i] + "_" + faculty + "_" + mode + ".txt";
                ifstream fin(filename);
                int last=0;
                while (fin >> last) {}
                    cout << colleges[i] << " " << faculty << " " << mode << " cutoff: Rank " << last << endl;
                    if(!last){
                          cout << colleges[i] << " " << faculty << " " << mode << " cutoff: No admission\n";
                    }
                    fin.close(); 
            }
        }
    }
}

   /* for (const string& college : colleges) {
        for (const string& faculty : faculties) {
            for (const string& mode : modes) {
                string filename = college + "_" + faculty + "_" + mode + ".txt";
                ifstream fin(filename);
                string last;
                while (getline(fin, last)) {}
                if (!last.empty()) {
                    cout << college << " " << faculty << " " << mode << " cutoff: Rank " << last << endl;
                } else {
                    cout << college << " " << faculty << " " << mode << " cutoff: No admission\n";
                }
            }
        }
    }
        */


void ioeadmin::viewStatistics() {
    cout << "Admin can view statistics here.\n";
    for (int i = 0; i < 4; ++i) {
    char apply, apply2;
    cout << "\nDo you want to apply to " << colleges[i] << " campus? (y/n): ";
    cin >> apply;

    if (apply == 'n' || apply == 'N') continue;
do {
    cout << "\nEnter your faculty and seat type preferences (4 choices):\n";
    cout << "Faculty Codes: 1 = BCT, 2 = BCE, 3 = BME\n";
    cout << "Type Codes   : 1 = Scholarship, 2 = Full Fee\n";
    int fac, type;
    cout << "Choice - Faculty code: ";
    cin >> fac;
    cout << "Choice - Type code: ";
    cin >> type;

    string filename = colleges[i] + "_" + faculties[fac-1] + "_" + modes[type-1] + ".txt";

    ifstream fin1(filename);
    if (!fin1) {
        cerr << "Failed to open " << filename << "\n";
        return;
    }

    // Open checkdata.txt ONCE per iteration
    ifstream fin("txtFile/checkdata.txt");
    if (!fin) {
        cerr << "Failed to open checkdata.txt\n";
        return;
    }

    int num;
    while (fin1 >> num) {
        fin.clear();         // Clear EOF and fail bits
        fin.seekg(0);        // Go back to the start of checkdata.txt for each num

        string line;
        bool found = false;
        while (getline(fin, line)) {
            istringstream ss(line);
            string name, location, numberStr;
            if (getline(ss, name, ',') &&
                getline(ss, location, ',') &&
                getline(ss, numberStr)) {

                int number = stoi(numberStr);
                if (number == num) {
                    cout << "Name: " << name << "\n";
                    cout << "Location: " << location << "\n";
                    cout << "Rank: " << num << "\n\n";
                    found = true;
                    break;  // stop after finding first match
                }
            }
        }
        if (!found) {
            cout << "No details found for rank " << num << "\n\n";
        }
    }

    fin1.close();
    fin.close();

    cout << "Do you want to see more? (y/n): ";
    cin >> apply2;

} while (apply2 == 'y' || apply2 == 'Y');

}
} 

void ioeadmin::logout() {
    cout << "Admin logged out successfully.\n";
}