#ifndef VEHICLE_FACTORY_H
#define VEHICLE_FACTORY_H

#include "../model/Vehicle.h"
#include "../model/Car.h"
#include "../model/Bike.h"
#include "../model/Truck.h"
#include "../enums/VehicleType.h"
#include <string>

using namespace std;

class VehicleFactory {
public:
    Vehicle* create(string number, VehicleType type) {
        switch (type) {
            case VehicleType::CAR:
                return new Car(number);
            case VehicleType::BIKE:
                return new Bike(number);
            case VehicleType::TRUCK:
                return new Truck(number);
        }
        return nullptr;
    }
};

#endif // VEHICLE_FACTORY_H
