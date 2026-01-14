#include "filehandler.h"
#include "utilities.h"
#include <fstream>
#include <iostream>
#include <sstream>
using namespace std;

void FileHandler::parseLine(const string& line, string tokens[], int& count, char delim) {
    count = 0;
    stringstream ss(line);
    string token;
    while (getline(ss, token, delim)) {
        tokens[count++] = StringHelper::trim(token);
    }
}
int FileHandler::loadTeachers(const string& filename, Teacher* teachers) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open " << filename << endl;
        return 0;
    }
    int count = 0;
    string line;
    while (getline(file, line) && count < max_items) {
        string tokens[10];
        int tokenCount;
        parseLine(line, tokens, tokenCount, ',');
        if (tokenCount >= 2) {
            teachers[count] = Teacher(tokens[0], tokens[1]);
            count++;
        }
    }
    file.close();
    return count;
}
int FileHandler::loadRooms(const string& filename, Room* rooms) {
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "Error: Cannot open " << filename << endl;
        return 0;
    }
    int count = 0;
    string line;
    while (getline(file, line) && count < max_items) {
        string tokens[10];
        int tokenCount;
        parseLine(line, tokens, tokenCount, ',');
        if (tokenCount >= 2) {
            int capacity = StringHelper::strToInt(tokens[1]);
            rooms[count] = Room(tokens[0], capacity);
            count++;
        }
    }
    file.close();
    return count;
}
int FileHandler::loadCourses(const string& filename, Course* courses) {
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "Error: Cannot open " << filename << endl;
        return 0;
    }
    int count = 0;
    string line;
    while (getline(file, line) && count < max_items) {
        string tokens[10];
        int tokenCount;
        parseLine(line, tokens, tokenCount, ',');
        if (tokenCount >= 5) {
            int credits = StringHelper::strToInt(tokens[2]);
            courses[count] = Course(tokens[0], tokens[1], credits, tokens[3], tokens[4]);
            count++;
        }
    }
    file.close();
    return count;
}
int FileHandler::loadSections(const string& filename, Section* sections) {
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "Error: Cannot open " << filename << endl;
        return 0;
    }

    int count = 0;
    string line;
    while (getline(file, line) && count < max_items) {
        string tokens[10];
        int tokenCount;
        parseLine(line, tokens, tokenCount, ',');
        if (tokenCount >= 4) {
            int year = StringHelper::strToInt(tokens[0]);
            int strength = StringHelper::strToInt(tokens[3]);
            sections[count] = Section(year, tokens[1], tokens[2], strength);
            count++;
        }
    }
    file.close();
    return count;
}
int FileHandler::loadRepeaters(const string& filename, Repeater* repeaters) {
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "Error: Cannot open " << filename << endl;
        return 0;
    }

    int count = 0;
    string line;

    while (getline(file, line) && count < max_items) {
        string tokens[10];
        int tokenCount;
        parseLine(line, tokens, tokenCount, ',');
        if (tokenCount >= 2) {
            int year = StringHelper::strToInt(tokens[0]);
            repeaters[count] = Repeater(year, tokens[1]);
            count++;
        }
    }
    file.close();
    return count;
}