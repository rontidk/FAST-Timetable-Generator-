#include "sections.h"
#include <iostream>
#include <sstream>
using namespace std;

Section::Section() : Entity(), year(0), sectionName(""), type(""), strength(0) {}
Section::Section(int yr, const string& secName, const string& tp, int str) {
    year = yr;
    sectionName = secName;
    type = tp;
    strength = str;
    stringstream ss;
    ss << yr << "-" << secName;
    id = ss.str();
}
void Section::display() {
    cout << "Section: " << year << "-" << sectionName << " (" << type << ", " << strength << " students)" << endl;
}
int Section::getYear() const {
    return year;
}
string Section::getSectionName() const {
    return sectionName;
}
int Section::getStrength() const {
    return strength;
}