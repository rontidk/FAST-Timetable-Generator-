#ifndef TIMETABLE_H
#define TIMETABLE_H

#include "teachers.h"
#include "rooms.h"
#include "courses.h"
#include "sections.h"
#include "repeaters.h"
#include "utilities.h"
#include <string>
using namespace std;

//the node class for each individual node of the Linked List
class ScheduledClass {
public:
    string course_id;
    string section_id;
    string room_id;
    string teacher_id;
    TimeSlot slot;
    bool repeater;
    ScheduledClass* next;
    //default constructor
    ScheduledClass();
    // display function
    void display() const;
};
// the actual linked list
class TimetableGenerator {
private:
    //pointers for arrays where data will be loaded from txt files
    Teacher* teachers;
    Room* rooms;
    Course* courses;
    Section* sections;
    Repeater* repeaters;
    // counters for counting data members
    int teacherCount;
    int roomCount;
    int courseCount;
    int sectionCount;
    int repeaterCount;
    // head pointer of linked list
    ScheduledClass* scheduleHead;
    int last_room_used;
    // for storing days i.e. 5 days
    string days[5];
    // for storing 6 time slots from 8 to 4 (with 1 hour gap)
    int timeSlots[6][2];
    // adds a new node to the liinked list
    void add_to_schedule(ScheduledClass* newClass);
    // checks if a section is already assigned to a class at a specific time slot
    bool check_conflict(const string& sectionID, const TimeSlot& slot);
    // checks if a teacher is already assigned to a class at a specific time slot
    bool check_teacher_conflict(const string& teacherID, const TimeSlot& slot);
    // checks if a room is already assigned to a class at a specific time slot
    bool check_room_conflict(const string& roomID, const TimeSlot& slot);
    // counter for how many lectures have already been scheduled for this course in this section because we are limiting each course to 2 classes per week
    int count_course_classes(const string& courseID, const string& sectionID);
    // this prevents alloting a section with too many classes each day because we are limiting each section to 3 classes per day
    int count_classes_per_day(const string& sectionID, const string& day);
    // Round-robin room selection. It finds a room whose capacity is greater than or equal to the strength of section 
    Room* find_suitable_room(int required_capacity);
    // the main core function which implements all of the functionalities
    bool schedule_class(const string& courseID, const string& sectionID, const string& teacherID, int strength, bool repetition = false);
    // this returns the number of students in a section when we want to calculate room strength
    int get_section_strength(const string& sectionID);
    // this returns the current strength of a room at a particular time slot
    int get_room_strength(const string& roomID, const TimeSlot& slot);
    // this returns the teacher assigned to a particular course
    string get_course_teacher(const string& courseID);
    // this function handles the scheduling of repeaters
    void handle_repeaters();
    // Helper function to schedule single class for repeaters
    bool schedule_single_class(const string& courseID, const string& sectionID,
        const string& teacherID, int strength,
        const TimeSlot* avoidSlot = nullptr);

public:
    // constructor
    TimetableGenerator();
    // destructor
    ~TimetableGenerator();
    // loads data from files
    void loadData();
    // generates the timetable
    void generateTimetable();
    // displays the timetable
    void displayTimetable();
    // saves the timetable to timetable.csv file
    void saveToFile(const string& filename);
};
#endif




