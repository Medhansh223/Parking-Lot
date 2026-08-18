#ifndef TRUCK_H
#define TRUCK_H

#include "Vehicle.h"

using namespace std;

class Truck : public Vehicle {
public:
    Truck(string number) {
        this->number = number;
    }

    VehicleType getType() override {
        return VehicleType::TRUCK;
    }
};

#endif // TRUCK_H
