#ifndef TEACHERS_H
#define TEACHERS_H

#include "utilities.h"
#include <string>
using namespace std;

class Teacher : public Entity {
private:
    string name;
public:
    Teacher();
    Teacher(const string& tId, const string& tName);
    void display() override;
    string getName() const;
};
#endif