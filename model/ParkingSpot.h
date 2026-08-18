#ifndef PARKING_SPOT_H
#define PARKING_SPOT_H

#include <string>
#include <atomic>
#include "../enums/VehicleType.h"

using namespace std;

class ParkingSpot {
private:
    string id;
    VehicleType allowedType;
    atomic<bool> occupied;

public:
    ParkingSpot() {}
    ParkingSpot(string id, VehicleType allowedType) {
        this->id = id;
        this->allowedType = allowedType;
        this->occupied = false;
    }

    ParkingSpot(const ParkingSpot& other) {
        this->id = other.id;
        this->allowedType = other.allowedType;
        this->occupied = other.occupied.load();
    }

    string getId() const {
        return id;
    }

    VehicleType getAllowedType() const {
        return allowedType;
    }

    bool tryOccupy() {
        bool current = false;
        if (occupied.compare_exchange_strong(current, true)) {
            return true;
        }
        return false;
    }

    void vacate() {
        occupied = false;
    }

    bool isOccupied() const {
        return occupied.load();
    }
};

#endif // PARKING_SPOT_H
