#ifndef GATE_H
#define GATE_H

#include <string>
#include "../enums/GateType.h"

using namespace std;

class ParkingLot;

class Gate {
protected:
    string id;
    ParkingLot* lot;

public:
    Gate() {}
    Gate(string id, ParkingLot* lot) {
        this->id = id;
        this->lot = lot;
    }
    ~Gate() {}

    string getId() {
        return id;
    }
    virtual GateType getType() = 0;
};

#endif // GATE_H
