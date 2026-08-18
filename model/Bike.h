#ifndef BIKE_H
#define BIKE_H

#include "Vehicle.h"

using namespace std;

class Bike : public Vehicle {
public:
    Bike(string number) {
        this->number = number;
    }

    VehicleType getType() override {
        return VehicleType::BIKE;
    }
};

#endif // BIKE_H
