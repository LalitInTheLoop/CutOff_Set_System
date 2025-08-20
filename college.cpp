#include "college.h"

vector<int> splitLine(const string& line) {
    vector<int> result;
    stringstream ss(line);
    string token;
    while (getline(ss, token, ',')) {
        result.push_back(stoi(token));
    }
    return result;
}

string joinLine(const vector<int>& data) {
    string result;
    for (size_t i = 0; i < data.size(); ++i) {
        result += to_string(data[i]);
        if (i != data.size() - 1)
            result += ",";
    }
    return result;
}

bool compareById(const Record& a, const Record& b) {
    return a.id < b.id;
}

void storeAndSortRecords(const string& filename, vector<int>& newData) {
    vector<Record> records;
    bool idExists = false;
    int newId = newData[0];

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

    if (idExists) {
        cout << "Error: ID " << newId << " already exists in the file.\n";
        return;
    }

    records.push_back({ newId, newData });
    sort(records.begin(), records.end(), compareById);

    ofstream outfile(filename);
    for (const auto& rec : records) {
        outfile << joinLine(rec.data) << endl;
    }

    cout << "Record added and file updated successfully.\n";
}
