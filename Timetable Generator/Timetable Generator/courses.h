#ifndef COURSES_H
#define COURSES_H

#include "utilities.h"
#include <string>
using namespace std;
// inheritance in action
class Course : public Entity {
private:
    string name;
    int credits;
    string teacherId;
    string semester;
public:
    Course();
    Course(const string& cId, const string& cName, int cr, const string& tId, const string& sem);
    void display() override;
    string getTeacherId() const;
    string getSemester() const;
    string getName() const;
    int getCredits() const;
};
#endif