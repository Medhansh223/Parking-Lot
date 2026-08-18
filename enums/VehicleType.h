#ifndef VEHICLE_TYPE_H
#define VEHICLE_TYPE_H

#include <string>

using namespace std;

enum class VehicleType {
    CAR,
    BIKE,
    TRUCK
};

inline string to_string(VehicleType type) {
    switch (type) {
        case VehicleType::CAR: return "CAR";
        case VehicleType::BIKE: return "BIKE";
        case VehicleType::TRUCK: return "TRUCK";
    }
    return "UNKNOWN";
}

#endif // VEHICLE_TYPE_H
