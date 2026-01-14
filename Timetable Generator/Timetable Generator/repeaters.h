#ifndef REPEATERS_H
#define REPEATERS_H

#include <string>
using namespace std;

class Repeater {
private:
    int year;
    string courseId;

public:
    Repeater();
    Repeater(int yr, const string& cId);
    int getYear() const;
    string getCourseId() const;
};
#endif