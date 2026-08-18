#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include "../enums/VehicleType.h"

using namespace std;

class Vehicle {
protected:
    string number;
    VehicleType type;

public:
    Vehicle() {}
    Vehicle(string num, VehicleType t) {
        this->number = num;
        this->type = t;
    }
    virtual ~Vehicle() {}

    string getNumber() {
        return number;
    }
    virtual VehicleType getType() = 0;
};

#endif // VEHICLE_H
