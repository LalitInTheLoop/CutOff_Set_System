/*#ifndef COLLEGE_H
#define COLLEGE_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// Function to split string by comma
vector<int> splitLine(const string& line) {
    vector<int> result;
    stringstream ss(line);
    string token;
    while (getline(ss, token, ',')) {
        result.push_back(stoi(token));
    }
    return result;
}

// Function to join vector into a string
string joinLine(const vector<int>& data) {
    string result;
    for (size_t i = 0; i < data.size(); ++i) {
        result += to_string(data[i]);
        if (i != data.size() - 1)
            result += ",";
    }
    return result;
}

// Struct to hold each record
struct Record {
    int id; // first column
    vector<int> data; // full row
};

// Sorting by ID
bool compareById(const Record& a, const Record& b) {
    return a.id < b.id;
}

void storeAndSortRecords(const string& filename, vector<int>& newData) {
    vector<Record> records;
    bool idExists = false;
    int newId = newData[0];

    // Step 1: Read existing file
    ifstream infile(filename);
    string line;
    while (getline(infile, line)) {
        vector<int> parsed = splitLine(line);
        if (parsed.empty()) continue;

        Record rec;
        rec.id = parsed[0];
        rec.data = parsed;

        if (rec.id == newId) {
            idExists = true;
            break;
        }

        records.push_back(rec);
    }
    infile.close();

    // Step 2: Check for duplicate
    if (idExists) {
        cout << "Error: ID " << newId << " already exists in the file.\n";
        return;
    }

    // Step 3: Add new record
    records.push_back({ newId, newData });

    // Step 4: Sort by ID
    sort(records.begin(), records.end(), compareById);

    // Step 5: Write back to file
    ofstream outfile(filename);
    for (const auto& rec : records) {
        outfile << joinLine(rec.data) << endl;
    }

    cout << "Record added and file updated successfully.\n";
}


#endif  //COLLEGE_H
*/
#ifndef COLLEGE_H
#define COLLEGE_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Record {
    int id;
    vector<int> data;
};

vector<int> splitLine(const string& line);
string joinLine(const vector<int>& data);
bool compareById(const Record& a, const Record& b);
void storeAndSortRecords(const string& filename, vector<int>& newData);

#endif  // COLLEGE_H
