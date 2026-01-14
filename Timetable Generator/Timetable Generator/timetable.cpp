#include "timetable.h"
#include "filehandler.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include<windows.h>
using namespace std;

//default constructor
ScheduledClass::ScheduledClass() : course_id(""), section_id(""), room_id(""), teacher_id(""), repeater(false), next(nullptr) {}

//display function
void ScheduledClass::display() const {
	cout << "Course: " << course_id << " | Section: " << section_id << " | Room: " << room_id << " | Teacher: " << teacher_id << " | ";
	slot.display();
	if (repeater) {
		cout << " (Repeaters)";
	}
	cout << endl;
}

// Constructor
TimetableGenerator::TimetableGenerator() {
	// dynamic arrays to hold relevant info
	teachers = new Teacher[100];
	rooms = new Room[100];
	courses = new Course[100];
	sections = new Section[100];
	repeaters = new Repeater[100];
	teacherCount = 0;
	roomCount = 0;
	courseCount = 0;
	sectionCount = 0;
	repeaterCount = 0;
	scheduleHead = nullptr;
	last_room_used = -1;
	// days
	days[0] = "Monday";
	days[1] = "Tuesday";
	days[2] = "Wednesday";
	days[3] = "Thursday";
	days[4] = "Friday";
	// time slots
	timeSlots[0][0] = 8;  timeSlots[0][1] = 9;
	timeSlots[1][0] = 9;  timeSlots[1][1] = 10;
	timeSlots[2][0] = 10; timeSlots[2][1] = 11;
	timeSlots[3][0] = 11; timeSlots[3][1] = 12;
	timeSlots[4][0] = 14; timeSlots[4][1] = 15;
	timeSlots[5][0] = 15; timeSlots[5][1] = 16;
}
// destructor
TimetableGenerator::~TimetableGenerator() {
	// delete dynamic arrays
	delete[] teachers;
	delete[] rooms;
	delete[] courses;
	delete[] sections;
	delete[] repeaters;
	// delete linked list
	while (scheduleHead != nullptr) {
		ScheduledClass* temp = scheduleHead;
		scheduleHead = scheduleHead->next;
		delete temp;
	}
}

// adds a new node to the liinked list
void TimetableGenerator::add_to_schedule(ScheduledClass* newClass) {
	newClass->next = nullptr;
	if (!scheduleHead) {
		scheduleHead = newClass;
		return;
	}
	ScheduledClass* temp = scheduleHead;
	while (temp->next != nullptr) {
		temp = temp->next;
	}
	temp->next = newClass;
}
// checks if a section is already assigned to a class at a specific time slot
bool TimetableGenerator::check_conflict(const string& sectionID, const TimeSlot& slot) {
	ScheduledClass* temp = scheduleHead;
	while (temp) {
		if (temp->section_id == sectionID && temp->slot.conflicts(slot)) {
			return true;
		}
		temp = temp->next;
	}
	return false;
}
// checks if a teacher is already assigned to a class at a specific time slot
bool TimetableGenerator::check_teacher_conflict(const string& teacherID, const TimeSlot& slot) {
	ScheduledClass* temp = scheduleHead;
	while (temp) {
		if (temp->teacher_id == teacherID && temp->slot.conflicts(slot)) {
			return true;
		}
		temp = temp->next;
	}
	return false;
}
// checks if a room is already assigned to a class at a specific time slot
bool TimetableGenerator::check_room_conflict(const string& roomID, const TimeSlot& slot) {
	ScheduledClass* temp = scheduleHead;
	while (temp) {
		if (temp->room_id == roomID && temp->slot.conflicts(slot)) {
			return true;
		}
		temp = temp->next;
	}
	return false;
}
// counter for how many lectures have already been scheduled for this course in this section because we are limiting each course to 2 classes per week
int TimetableGenerator::count_course_classes(const string& courseID, const string& sectionID) {
	int count = 0;
	ScheduledClass* temp = scheduleHead;
	while (temp) {
		if (temp->course_id == courseID && temp->section_id == sectionID) {
			count++;
		}
		temp = temp->next;
	}
	return count;
}
// this prevents alloting a section with too many classes each day because we are limiting each section to 3 classes per day
int TimetableGenerator::count_classes_per_day(const string& sectionID, const string& day) {
	int count = 0;
	ScheduledClass* temp = scheduleHead;
	while (temp) {
		if (temp->section_id == sectionID && temp->slot.getDay() == day)
			count++;
		temp = temp->next;
	}
	return count;
}
// It finds a room whose capacity is greater than or equal to the strength of section 
Room* TimetableGenerator::find_suitable_room(int required_capacity) {
	if (roomCount == 0) {
		return nullptr;
	}
	for (int attempt = 0; attempt < roomCount; attempt++) {
		last_room_used = (last_room_used + 1) % roomCount;
		if (rooms[last_room_used].getCapacity() >= required_capacity) {
			return &rooms[last_room_used];
		}
	}
	// fallback meaning that it staarts checking the rooms from beginning
	for (int i = 0; i < roomCount; i++)
		if (rooms[i].getCapacity() >= required_capacity) {
			return &rooms[i];
		}
	return nullptr;
}
// the main core function which implements all of the functionalities
bool TimetableGenerator::schedule_class(const string& courseID, const string& sectionID, const string& teacherID, int strength, bool repetition) {
	if (count_course_classes(courseID, sectionID) >= 2) {
		return true;
	}
	Room* room = find_suitable_room(strength);
	if (!room) {
		return false;
	}
	for (int d = 0; d < 5; d++) {
		if (count_classes_per_day(sectionID, days[d]) >= 3) {
			continue;
		}
		for (int t = 0; t < 6; t++) {
			TimeSlot slot(days[d], timeSlots[t][0], timeSlots[t][1]);
			if (!check_conflict(sectionID, slot) && !check_teacher_conflict(teacherID, slot) && !check_room_conflict(room->getId(), slot)) {
				ScheduledClass* newClass = new ScheduledClass();
				newClass->course_id = courseID;
				newClass->section_id = sectionID;
				newClass->room_id = room->getId();
				newClass->teacher_id = teacherID;
				newClass->slot = slot;
				newClass->repeater = repetition;
				add_to_schedule(newClass);
				if (count_course_classes(courseID, sectionID) < 2) {
					return schedule_class(courseID, sectionID, teacherID, strength, repetition);
				}
				return true;
			}
		}
	}
	return false;
}

// this returns the number of students in a section when we want to calculate room strength
int TimetableGenerator::get_section_strength(const string& sectionID) {
	for (int i = 0; i < sectionCount; i++) {
		if (sections[i].getId() == sectionID)
			return sections[i].getStrength();
	}
	return 1; // default for repeater
}
// this returns the current strength of a room at a particular time slot
int TimetableGenerator::get_room_strength(const string& roomID, const TimeSlot& slot) {
	int load = 0;
	ScheduledClass* temp = scheduleHead;
	while (temp) {
		if (temp->room_id == roomID && temp->slot.conflicts(slot)) {
			load += get_section_strength(temp->section_id);
		}
		temp = temp->next;
	}
	return load;
}

string TimetableGenerator::get_course_teacher(const string& courseID) {
	for (int i = 0; i < courseCount; i++)
		if (courses[i].getId() == courseID) {
			return courses[i].getTeacherId();
		}
	return "";
}

bool TimetableGenerator::schedule_single_class(const string& courseID, const string& sectionID,
	const string& teacherID, int strength,
	const TimeSlot* avoidSlot) {
	Room* room = find_suitable_room(strength);
	if (!room) {
		return false;
	}

	for (int d = 0; d < 5; d++) {
		if (count_classes_per_day(sectionID, days[d]) >= 3) {
			continue;
		}
		for (int t = 0; t < 6; t++) {
			TimeSlot slot(days[d], timeSlots[t][0], timeSlots[t][1]);

			// Skip if this is the slot we want to avoid
			if (avoidSlot && slot.conflicts(*avoidSlot)) {
				continue;
			}

			// Check section conflict first
			if (check_conflict(sectionID, slot)) {
				continue;
			}

			if (!check_teacher_conflict(teacherID, slot) &&
				!check_room_conflict(room->getId(), slot)) {

				ScheduledClass* newClass = new ScheduledClass();
				newClass->course_id = courseID;
				newClass->section_id = sectionID;
				newClass->room_id = room->getId();
				newClass->teacher_id = teacherID;
				newClass->slot = slot;
				newClass->repeater = true;
				add_to_schedule(newClass);
				return true;
			}
		}
	}
	return false;
}

// Completely Fixed handle_repeaters() function
void TimetableGenerator::handle_repeaters() {
	if (repeaterCount == 0) return;

	// Step 1: Group repeaters by course
	struct CourseRepeaterGroup {
		string courseId;
		int repeaterYears[100];
		int count;
		CourseRepeaterGroup() : courseId(""), count(0) {}
	};

	CourseRepeaterGroup groups[100];
	int groupCount = 0;

	// Group repeaters by course
	for (int r = 0; r < repeaterCount; r++) {
		string courseId = repeaters[r].getCourseId();
		int year = repeaters[r].getYear();

		int groupIndex = -1;
		for (int g = 0; g < groupCount; g++) {
			if (groups[g].courseId == courseId) {
				groupIndex = g;
				break;
			}
		}

		if (groupIndex == -1) {
			groups[groupCount].courseId = courseId;
			groups[groupCount].repeaterYears[0] = year;
			groups[groupCount].count = 1;
			groupCount++;
		}
		else {
			groups[groupIndex].repeaterYears[groups[groupIndex].count] = year;
			groups[groupIndex].count++;
		}
	}

	// Step 2: Process each course group
	for (int g = 0; g < groupCount; g++) {
		string courseId = groups[g].courseId;
		int totalRepeaters = groups[g].count;

		// Find ALL original classes for this course (there should be 2 per section)
		ScheduledClass* originalClasses[10];
		int originalCount = 0;

		ScheduledClass* temp = scheduleHead;
		while (temp && originalCount < 10) {
			if (temp->course_id == courseId && !temp->repeater) {
				originalClasses[originalCount++] = temp;
			}
			temp = temp->next;
		}

		// Track which repeaters can fit in which original classes
		bool fitted[100];
		for (int i = 0; i < totalRepeaters; i++) {
			fitted[i] = false;
		}

		// Try to fit each repeater into existing original classes
		for (int i = 0; i < totalRepeaters; i++) {
			int repeaterYear = groups[g].repeaterYears[i];

			// Find repeater's section
			Section* repeaterSection = nullptr;
			for (int s = 0; s < sectionCount; s++) {
				if (sections[s].getYear() == repeaterYear) {
					repeaterSection = &sections[s];
					break;
				}
			}

			if (!repeaterSection) continue;

			// Try each original class
			for (int oc = 0; oc < originalCount; oc++) {
				ScheduledClass* origClass = originalClasses[oc];

				// Check section conflict
				if (check_conflict(repeaterSection->getId(), origClass->slot)) {
					continue;
				}

				// Find room
				Room* roomPtr = nullptr;
				for (int r = 0; r < roomCount; r++) {
					if (rooms[r].getId() == origClass->room_id) {
						roomPtr = &rooms[r];
						break;
					}
				}

				if (!roomPtr) continue;

				// Check room capacity
				int currentLoad = get_room_strength(roomPtr->getId(), origClass->slot);
				if (currentLoad + 1 > roomPtr->getCapacity()) {
					continue;
				}

				// Check if already scheduled
				bool alreadyExists = false;
				temp = scheduleHead;
				while (temp) {
					if (temp->course_id == courseId &&
						temp->section_id == repeaterSection->getId() &&
						temp->slot.conflicts(origClass->slot)) {
						alreadyExists = true;
						break;
					}
					temp = temp->next;
				}

				if (alreadyExists) continue;

				// SUCCESS - Add this repeater to the original class
				ScheduledClass* repeaterClass = new ScheduledClass();
				repeaterClass->course_id = courseId;
				repeaterClass->section_id = repeaterSection->getId();
				repeaterClass->room_id = origClass->room_id;
				repeaterClass->teacher_id = origClass->teacher_id;
				repeaterClass->slot = origClass->slot;
				repeaterClass->repeater = true;
				add_to_schedule(repeaterClass);

				fitted[i] = true;
				break; // This repeater is fitted for this lecture, move to next
			}
		}

		// Step 3: For repeaters that couldn't fit, create ONE shared class
		int unfittedCount = 0;
		for (int i = 0; i < totalRepeaters; i++) {
			if (!fitted[i]) unfittedCount++;
		}

		if (unfittedCount > 0) {
			// Find first unfitted repeater's section
			Section* mainRepeaterSection = nullptr;
			for (int i = 0; i < totalRepeaters; i++) {
				if (!fitted[i]) {
					int repeaterYear = groups[g].repeaterYears[i];
					for (int s = 0; s < sectionCount; s++) {
						if (sections[s].getYear() == repeaterYear) {
							mainRepeaterSection = &sections[s];
							break;
						}
					}
					if (mainRepeaterSection) break;
				}
			}

			if (mainRepeaterSection) {
				// Schedule ONE single class (not 2) for the main repeater section
				bool scheduled = schedule_single_class(courseId, mainRepeaterSection->getId(),
					get_course_teacher(courseId),
					unfittedCount);

				if (scheduled) {
					// Find the newly created class
					ScheduledClass* newRepeaterClass = nullptr;
					temp = scheduleHead;
					while (temp) {
						if (temp->course_id == courseId &&
							temp->section_id == mainRepeaterSection->getId() &&
							temp->repeater) {
							newRepeaterClass = temp;
						}
						temp = temp->next;
					}

					if (newRepeaterClass) {
						// Add other unfitted repeaters to this SAME class
						for (int i = 0; i < totalRepeaters; i++) {
							if (!fitted[i]) {
								int repeaterYear = groups[g].repeaterYears[i];

								Section* repeaterSection = nullptr;
								for (int s = 0; s < sectionCount; s++) {
									if (sections[s].getYear() == repeaterYear) {
										repeaterSection = &sections[s];
										break;
									}
								}

								if (!repeaterSection) continue;

								// Skip if it's the main section (already added)
								if (repeaterSection->getId() == mainRepeaterSection->getId()) {
									continue;
								}

								// Check conflict
								if (check_conflict(repeaterSection->getId(), newRepeaterClass->slot)) {
									continue;
								}

								// Check if already exists
								bool alreadyExists = false;
								temp = scheduleHead;
								while (temp) {
									if (temp->course_id == courseId &&
										temp->section_id == repeaterSection->getId() &&
										temp->slot.conflicts(newRepeaterClass->slot)) {
										alreadyExists = true;
										break;
									}
									temp = temp->next;
								}

								if (!alreadyExists) {
									ScheduledClass* additionalRepeater = new ScheduledClass();
									additionalRepeater->course_id = courseId;
									additionalRepeater->section_id = repeaterSection->getId();
									additionalRepeater->room_id = newRepeaterClass->room_id;
									additionalRepeater->teacher_id = newRepeaterClass->teacher_id;
									additionalRepeater->slot = newRepeaterClass->slot;
									additionalRepeater->repeater = true;
									add_to_schedule(additionalRepeater);
								}
							}
						}
					}
				}
			}
		}
	}
}

// loads data from files
void TimetableGenerator::loadData() {
	FileHandler fh;
	teacherCount = fh.loadTeachers("teachers.csv", teachers);
	roomCount = fh.loadRooms("rooms.csv", rooms);
	courseCount = fh.loadCourses("courses.csv", courses);
	sectionCount = fh.loadSections("sections.csv", sections);
	repeaterCount = fh.loadRepeaters("repeaters.csv", repeaters);
}
// generates the timetable
void TimetableGenerator::generateTimetable() {
	for (int s = 0; s < sectionCount; s++) {
		int sectionYear = sections[s].getYear();
		for (int c = 0; c < courseCount; c++) {
			string courseSem = courses[c].getSemester();
			stringstream ss;
			ss << sectionYear << "-" << sections[s].getSectionName();
			string sectionId = ss.str();
			if (courseSem == sectionId) {
				schedule_class(courses[c].getId(), sections[s].getId(), courses[c].getTeacherId(), sections[s].getStrength());
			}
		}
	}
	// now deal with repeaters
	handle_repeaters();
}

void setColor(int color) {
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
// *** COLOR ADDITION END ***

void TimetableGenerator::displayTimetable() {
	for (int s = 0; s < sectionCount; s++) {

		// *** COLOR ADDITION START ***
		setColor(14);  // yellow color for section heading
		// *** COLOR ADDITION END ***
		cout << endl << "Section: " << sections[s].getId() << endl;
		setColor(7); // reset to white
		ScheduledClass* temp = scheduleHead;
		while (temp) {
			if (temp->section_id == sections[s].getId()) {
				// Course
				setColor(11); // Cyan
				cout << "Course: " << temp->course_id << " | ";
				// Section
				setColor(7); // White
				cout << "Section: " << temp->section_id << " | ";
				// Room
				setColor(13); // Magenta
				cout << "Room: " << temp->room_id << " | ";
				// Teacher
				setColor(10); // Green
				cout << "Teacher: " << temp->teacher_id << " | ";
				// Time
				setColor(9); // Blue
				temp->slot.display();
				// Repeater tag
				if (temp->repeater) {
					setColor(12); // Red
					cout << " (Repeaters)";
				}
				setColor(7); // Reset after each line
				cout << endl;
			}
			temp = temp->next;
		}
	}
}

void TimetableGenerator::saveToFile(const string& filename) {
	ofstream file(filename);
	if (!file.is_open()) {
		cout << "Error: Cannot create output file" << endl;
		return;
	}
	file << "<<<<<<<<<<< TIMETABLE >>>>>>>>>>>>" << endl;
	for (int s = 0; s < sectionCount; s++) {
		file << endl << "Section: " << sections[s].getId() << endl;
		file << "----------------------------------------" << endl;
		ScheduledClass* temp = scheduleHead;
		while (temp) {
			if (temp->section_id == sections[s].getId()) {
				file << "Course: " << temp->course_id << " , Teacher: " << temp->teacher_id << " , Room: " << temp->room_id << " , " << temp->slot.getDay()
					<< " " << temp->slot.getStartTime() << ":00-" << temp->slot.getEndTime() << ":00";
				if (temp->repeater) {
					file << " (REPEATER)";
				}
				file << endl;
			}
			temp = temp->next;
		}
	}
	file.close();
}
