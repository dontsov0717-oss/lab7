#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <iostream>
#include <sstream>
using namespace std;

enum Score {
    Unsatisfactorily = 2,
    Satisfactorily,
    Good,
    Excellent
};

struct Student {
    string Name;
    int Year;
    map<string, Score> RecordBook;
};

using Groups = map<string, vector<Student>>;

void saveToFile(const string& filename, const Groups& groups) {
    ofstream out(filename);
    for (const auto& [group, students] : groups) {
        for (const auto& student : students) {
            out << group << ' ' << student.Name << ' ' << student.Year << ' ';
            for (const auto& [subject, score] : student.RecordBook) {
                out << subject << ' ' << score << ' ';
            }

        }
        out << endl;
    }
    out.close();
}

void loadFromFile(const string& filename, Groups& outGroups) {
    ifstream in(filename);
    string line;
    while (getline(in, line)) {
        istringstream iss(line);
        string groupName;
        iss >> groupName;
        outGroups[groupName] = {};
        while (iss) {
            Student s;
            if (!(iss >> s.Name >> s.Year)) break;
            while (true) {
                string subject;
                int score;
                if (!(iss >> subject >> score)) break;
                if (!subject.empty() && isupper(subject[0])) {
                    iss.seekg(-static_cast<int>(subject.length() + 1 + to_string(score).length() + 1), ios_base::cur);
                    break;
                }
                s.RecordBook[subject] = static_cast<Score>(score);
            }
            outGroups[groupName].push_back(s);
        }
    }
}
