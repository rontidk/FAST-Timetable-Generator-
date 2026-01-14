#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include "teachers.h"
#include "rooms.h"
#include "courses.h"
#include "sections.h"
#include "repeaters.h"
#include <string>
using namespace std;

class FileHandler {
private:
    static const int max_items = 100;
    void parseLine(const string& line, string tokens[], int& count, char delim);
public:
    int loadTeachers(const string& filename, Teacher* teachers);
    int loadRooms(const string& filename, Room* rooms);
    int loadCourses(const string& filename, Course* courses);
    int loadSections(const string& filename, Section* sections);
    int loadRepeaters(const string& filename, Repeater* repeaters);
};
#endif