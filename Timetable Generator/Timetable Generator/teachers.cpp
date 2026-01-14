#include "teachers.h"
#include <iostream>
using namespace std;

Teacher::Teacher() : Entity(), name("") {}
Teacher::Teacher(const string& tId, const string& tName) {
    id = tId;
    name = tName;
}
void Teacher::display() {
    cout << "Teacher: " << id << " - " << name << endl;
}
string Teacher::getName() const {
    return name;
}
