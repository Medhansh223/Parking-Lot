#ifndef ENTRY_GATE_H
#define ENTRY_GATE_H

#include "Gate.h"
#include "Ticket.h"
#include "Vehicle.h"
#include "../service/ParkingLot.h"
#include <ctime>

using namespace std;

class EntryGate : public Gate {
public:
    EntryGate(string id, ParkingLot* lot) {
        this->id = id;
        this->lot = lot;
    }

    GateType getType() override {
        return GateType::ENTRY;
    }

    Ticket parkVehicle(Vehicle* vehicle, time_t entryTime) {
        return lot->parkVehicle(vehicle, entryTime);
    }
};

#endif // ENTRY_GATE_H
