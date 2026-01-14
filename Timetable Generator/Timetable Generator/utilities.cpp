#include "utilities.h"
#include <iostream>
using namespace std;

int StringHelper::strToInt(const string& str) {
    int result = 0;
    for (size_t i = 0; i < str.length() && str[i] >= '0' && str[i] <= '9'; i++) {
        result = result * 10 + (str[i] - '0');
    }
    return result;
}

string StringHelper::trim(const string& str) {
    size_t start = 0;
    while (start < str.length() && str[start] == ' ') start++;

    size_t end = str.length();
    while (end > start && (str[end - 1] == ' ' || str[end - 1] == '\r' || str[end - 1] == '\n')) {
        end--;
    }
    return str.substr(start, end - start);
}
TimeSlot::TimeSlot() : day(""), startTime(0), endTime(0) {}
TimeSlot::TimeSlot(const string& d, int start, int end)
    : day(d), startTime(start), endTime(end) {
}
bool TimeSlot::conflicts(const TimeSlot& other) const {
    // checks if the days are the same
    if (day != other.day) {
        return false;
    }
    // checks if the time slots overlap
    return !(endTime <= other.startTime || startTime >= other.endTime);
}
string TimeSlot::getDay() const {
    return day;
}
int TimeSlot::getStartTime() const {
    return startTime;
}
int TimeSlot::getEndTime() const {
    return endTime;
}
void TimeSlot::display() const {
    cout << day << " " << startTime << ":00-" << endTime << ":00";
}
Entity::Entity() : id("") {}
Entity::~Entity() {}
string Entity::getId() const {
    return id;
}
void Entity::setId(const string& newId) {
    id = newId;
}
