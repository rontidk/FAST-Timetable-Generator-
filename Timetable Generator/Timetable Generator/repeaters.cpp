#include "repeaters.h"
using namespace std;

Repeater::Repeater() : year(0), courseId("") {}
Repeater::Repeater(int yr, const string& cId) : year(yr), courseId(cId) {}
int Repeater::getYear() const {
	return year;
}
string Repeater::getCourseId() const {
	return courseId;
}