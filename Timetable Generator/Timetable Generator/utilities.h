#ifndef UTILITIES_H
#define UTILITIES_H
// an enforce to make sure the header file is included only once
#include <string>
using namespace std;

class StringHelper {
public:
    // making the function static allows it to be called without creating an object
    static int strToInt(const string& str); // converts string to integer
    static string trim(const string& str); // removes leading spaces from strings
};

class TimeSlot {
private:
    string day;
    int startTime;
    int endTime;

public:
    //constructor
    TimeSlot();
    //destructor
    TimeSlot(const string& d, int start, int end);
    //checks conflicts
    bool conflicts(const TimeSlot& other) const;
    //setter
    string getDay() const;
    //getters
    int getStartTime() const;
    int getEndTime() const;
    //display func
    void display() const;
};
//abstract class (for polymorphism)
class Entity {
protected:
    string id;

public:
    Entity();
    virtual ~Entity();
    virtual void display() = 0;
    string getId() const;
    void setId(const string& newId);
};
#endif //Closes the header guard / the enforce