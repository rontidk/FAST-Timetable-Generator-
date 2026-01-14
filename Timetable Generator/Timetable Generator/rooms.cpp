#include "rooms.h"
#include <iostream>
using namespace std;

Room::Room() : Entity(), capacity(0) {}
Room::Room(const string& roomId, int cap) {
    id = roomId;
    capacity = cap;
}
void Room::display() {
    cout << "Room: " << id << " (Capacity: " << capacity << ")" << endl;
}
int Room::getCapacity() const {
    return capacity;
}
