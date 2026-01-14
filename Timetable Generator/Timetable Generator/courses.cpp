#include "courses.h"
#include <iostream>
using namespace std;

Course::Course() : Entity(), name(""), credits(0), teacherId(""), semester("") {}

Course::Course(const string& cId, const string& cName, int cr, const string& tId, const string& sem) {
    id = cId;
    name = cName;
    credits = cr;
    teacherId = tId;
    semester = sem;
}

void Course::display() {
    cout << "Course: " << id << " - " << name << " (" << credits << " credits)" << endl;
}

string Course::getTeacherId() const {
    return teacherId;
}
string Course::getSemester() const {
    return semester;
}
string Course::getName() const {
    return name;
}
int Course::getCredits() const {
    return credits;
}