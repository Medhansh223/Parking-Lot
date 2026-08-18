#ifndef EXIT_GATE_H
#define EXIT_GATE_H

#include "Gate.h"
#include "../enums/PaymentMode.h"
#include "../service/ParkingLot.h"
#include <ctime>

using namespace std;

class ExitGate : public Gate {
public:
    ExitGate(string id, ParkingLot* lot) {
        this->id = id;
        this->lot = lot;
    }

    GateType getType() override {
        return GateType::EXIT;
    }

    void unparkVehicle(const string& ticketId, time_t exitTime, PaymentMode paymentMode) {
        lot->unparkVehicle(ticketId, exitTime, paymentMode);
    }
};

#endif // EXIT_GATE_H
