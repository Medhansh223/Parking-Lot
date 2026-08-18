#ifndef PARKING_FLOOR_H
#define PARKING_FLOOR_H

#include <string>
#include <unordered_map>
#include "ParkingSpot.h"
#include "../enums/VehicleType.h"

using namespace std;

class ParkingFloor {
private:
    string id;
    unordered_map<string, ParkingSpot> spots;

public:
    ParkingFloor() {}
    ParkingFloor(string id) {
        this->id = id;
    }

    string getId() const {
        return id;
    }

    void addSpot(const ParkingSpot& spot) {
        spots.insert({spot.getId(), spot});
    }

    ParkingSpot* findAvailableSpot(VehicleType vehicleType) {
        for (auto& pair : spots) {
            ParkingSpot& spot = pair.second;
            if (spot.getAllowedType() == vehicleType && spot.tryOccupy()) {
                return &spot;
            }
        }
        return nullptr;
    }
    
    unordered_map<string, ParkingSpot>& getSpots() {
        return spots;
    }

    const unordered_map<string, ParkingSpot>& getSpots() const {
        return spots;
    }
};

#endif // PARKING_FLOOR_H
