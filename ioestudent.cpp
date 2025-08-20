#include "ioestudent.h"
#include "checkFunction.h"
#include "college.h"

using namespace std;

const string colleges[4] = {"pulchowk", "thapathali", "paschimanchal", "purwanchal"};
const string faculties[3] = {"computer", "civil", "mechanical"};
const string modes[2] = {"scholarship", "fullfee"};


Check checker;

// Structure to store applicant data
struct Applicant {
    int rank;
    vector<int> choices; // 8 elements: fac1,type1,fac2,type2,fac3,type3,fac4,type4

    // Convert to line for file writing
    string toLine() const {
        string line = to_string(rank);
        for (int val : choices) {
            line += "," + to_string(val);
        }
        return line;
    }

    // Parse from a line of file
    static Applicant fromLine(const string& line) {
        Applicant a;
        stringstream ss(line);
        string token;
        getline(ss, token, ',');
        a.rank = stoi(token);
        while (getline(ss, token, ',')) {
            a.choices.push_back(stoi(token));
        }
        return a;
    }
};

// Display helper for faculty
string getFacultyName(int code) {
    if (code == 1) return "BCT";
    if (code == 2) return "BCE";
    if (code == 3) return "BME";
    return "Unknown";
}

// Display helper for type
string getTypeName(int code) {
    return (code == 1) ? "Scholarship" : "Full Fee";
}

// Check if rank already exists
bool isDuplicateRank(const vector<Applicant>& list, int rank) {
    for (const auto& a : list) {
        if (a.rank == rank)
            return true;
    }
    return false;
}


// Checks if the rank already exists in the college file
bool ioestudent::rankExistsInCollege(const string& collegeFile, int rank) {
    ifstream fin(collegeFile);
    if (!fin) {
        // File does not exist, so rank pani exist gardaina
        return false;
    }

    string line;
    while (getline(fin, line)) {
        stringstream ss(line);
        string token;
        
        // Read the first token (which should be rank)
        if (getline(ss, token, ',')) {
            int existingRank = stoi(token);
            if (existingRank == rank) {
                return true; // Rank already exists
            }
        }
    }
    return false; // Not found
}


void ioestudent::student() {
    cout << "STUDENT DETAILS:\n\nEnter your details:\n";
    cout << "Name: ";
    cin.ignore();
    cin.getline(name, 50);
    cout << "Address: ";
    cin.getline(address, 50);
    cout << "Rank: ";
    cin >> rank;
   
std::string rankStr = std::to_string(rank);
if(checker.checkEligibility(name, address, rankStr)==true)
{
    cout<<"Checking eligibility" <<endl; 
//system("clear");
cout << "\n\n\n\n=====>>> WELCOME TO IOE ADMISSION <<<=====";
cout << "\n\nYour rank is: " << rank << endl;



for (int i = 0; i < 4; ++i) {
    char apply;
    cout << "\nDo you want to apply to " << colleges[i] << " campus? (y/n): ";
    cin >> apply;

    if (apply == 'n' || apply == 'N') continue;

    string filename = colleges[i] + "_applicants.txt";
    if (rankExistsInCollege(filename, rank)) {
        cout << "You have already applied to " << colleges[i] << " campus with this rank. Skipping...\n";
        continue;
    }

     vector<Applicant> applicants;

    // Step 1: Load existing applicants
    ifstream infile(filename);
    string line;
    while (getline(infile, line)) {
        if (!line.empty())
            applicants.push_back(Applicant::fromLine(line));
    }
    infile.close();

    // Step 2: Take new applicant input
    Applicant newApp;
    newApp.rank= rank;

    if (isDuplicateRank(applicants, newApp.rank)) {
        cout << "Error: Duplicate rank. Application not saved.\n";
        return;
    }

    cout << "\nEnter your faculty and seat type preferences (4 choices):\n";
    cout << "Faculty Codes: 1 = BCT, 2 = BCE, 3 = BME\n";
    cout << "Type Codes   : 1 = Scholarship, 2 = Full Fee\n";

    for (int i = 1; i <= 4; ++i) {
        int fac, type;
        cout << "Choice " << i << " - Faculty code: ";
        cin >> fac;
        cout << "Choice " << i << " - Type code: ";
        cin >> type;
        newApp.choices.push_back(fac);
        newApp.choices.push_back(type);
    }

    // Step 3: Insert at correct position
    auto pos = lower_bound(applicants.begin(), applicants.end(), newApp,
        [](const Applicant& a, const Applicant& b) {
            return a.rank < b.rank;
        });
    applicants.insert(pos, newApp);

    // Step 4: Save all applicants back to file
    ofstream outfile(filename);
    for (const auto& app : applicants) {
        outfile << app.toLine() << '\n';
    }
    outfile.close();

    cout << "\n Application saved successfully in correct position!\n";
   }
 }
}

bool ioestudent::admissionSearch(string fileName, int givenRank){
     ifstream fin(fileName);
     int rank;
     while(fin >> rank){
        if(rank == givenRank){
            return true;
        }
     }
     return false;
}

void ioestudent::checkStatus() {
    system("cls");
    cout << "\n\n==== CHECK ADMISSION STATUS ====\n";
    cout << "STUDENT DETAILS:\n\nEnter your details:\n";
    cout << "Name: ";
    cin.ignore();
    cin.getline(name, 50);
    cout << "Address: ";
    cin.getline(address, 50);
    cout << "Rank: ";
    cin >> rank;
   
std::string rankStr = std::to_string(rank);
if(checker.checkEligibility(name, address, rankStr)==true){
    for (int i = 0; i < 4; i++) {
    char apply;
    cout << "\nHave you applied to " << colleges[i] << " campus? (y/n): ";
    cin >> apply;

    if (apply == 'n' || apply == 'N') continue;

    string filename = colleges[i] + "_applicants.txt";
       if (rankExistsInCollege(filename, rank)==true) {
           cout << "You have applied to " << colleges[i] << " campus with this rank.....\n";
           for(int k=0; k<3; k++){
           // cout<<"first loop.......\n";
             for(int l=0; l<2; l++){
               // cout<<"second loop.......\n";
                if(admissionSearch(colleges[i] + "_" + faculties[k] + "_" + modes[l]+".txt",rank)==true){
                    cout<<"==== CONGRATULATIONS ====\n";
                 cout<<"You have admission to "<<colleges[i]<<" campus"<<endl;
                 cout<<"Faculty: "<<faculties[k]<<" engineering"<<endl;
                  cout<<"As "<<modes[l]<<" student"<<endl;
                  break;
                }
              }   
            }
          
        }
        else{
            cout<<"You haven't applied to this collage......\n";
        }
        

    }

  }
  else{
    cout<<"==== WRONG INFORMATION ====\n";
    return;
  } 
}

