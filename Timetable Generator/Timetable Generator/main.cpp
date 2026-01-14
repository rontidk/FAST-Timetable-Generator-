#include "timetable.h"
#include <iostream>
using namespace std;

int main() {
    cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
    cout << "    FAST UNIVERSITY TIMETABLE GENERATOR " << endl;
    cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;

    TimetableGenerator generator;

    generator.loadData();
    generator.generateTimetable();
    generator.displayTimetable();
    generator.saveToFile("timetable_output.csv");

    cout << endl << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
    cout << "    Generation Successful ;) " << endl;
    cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;

    return 0;
}