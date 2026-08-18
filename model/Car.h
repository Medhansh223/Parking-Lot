#ifndef CAR_H
#define CAR_H

#include "Vehicle.h"

using namespace std;

class Car : public Vehicle {
public:
    Car(string number) {
        this->number = number;
    }

    VehicleType getType() override {
        return VehicleType::CAR;
    }
};

#endif // CAR_H
