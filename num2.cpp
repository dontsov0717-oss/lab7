#include <fstream>
#include <vector>
#include <string>
#include <iostream>
#include <sstream>
using namespace std;

struct Book{
    string Author;
    string Title;
    int Year;
};

void saveToFile(const string& filename, const vector<Book>& data) {
    ofstream out(filename);
    for (const auto& book : data) {
        out << book.Author << ' ' << book.Title << ' ' << book.Year <<  '\n';
    }
    out.close();
}

void loadFromFile(const string& filename, vector<Book>& outData) {
    ifstream in(filename);
    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        Book book;
        string year;
        getline(ss, book.Author, ' ');
        getline(ss, book.Title, ' ');
        getline(ss, year);
        book.Year = stoi(year);
        outData.push_back(book);
    }
    in.close();
}
