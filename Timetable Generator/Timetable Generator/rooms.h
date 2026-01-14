#ifndef ROOMS_H
#define ROOMS_H

#include "utilities.h"
#include <string>
using namespace std;

class Room : public Entity {
private:
    int capacity;
public:
    Room();
    Room(const string& roomId, int cap);
    void display() override;
    int getCapacity() const;
};
#endif