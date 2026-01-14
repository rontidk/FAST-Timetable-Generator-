#ifndef SECTIONS_H
#define SECTIONS_H

#include "utilities.h"
#include <string>
using namespace std;

class Section : public Entity {
private:
    int year;
    string sectionName;
    string type;
    int strength;
public:
    Section();
    Section(int yr, const string& secName, const string& tp, int str);
    void display() override;
    int getYear() const;
    string getSectionName() const;
    int getStrength() const;
};
#endif