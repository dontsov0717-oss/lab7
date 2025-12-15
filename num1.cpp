#include <fstream>
#include <vector>
#include <string>
#include <iostream>
using namespace std;

void saveToFile(const string& filename, const vector<string>& data) {
    ofstream out(filename);
    for (const auto& word : data) {
        out << word << " ";
    }
    out.close();
}

void loadFromLine(const string& filename, vector<string>& outData) {
    ifstream in(filename);
    string word;
    while (getline(in, word)) {
        outData.push_back(word);
    }
    in.close();
}
