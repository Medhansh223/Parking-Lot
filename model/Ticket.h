#ifndef TICKET_H
#define TICKET_H

#include <string>
#include <ctime>
#include "Vehicle.h"
#include "../enums/PaymentStatus.h"

using namespace std;

class Ticket {
private:
    string ticketId;
    time_t entryTime;
    Vehicle* vehicle;
    string floorId;
    string spotId;
    PaymentStatus paymentStatus;

public:
    Ticket() {
        this->vehicle = nullptr;
        this->paymentStatus = PaymentStatus::PENDING;
    }
    
    Ticket(string ticketId, time_t entryTime, Vehicle* vehicle,
        string floorId, string spotId, PaymentStatus status) {
        this->ticketId = ticketId;
        this->entryTime = entryTime;
        this->vehicle = vehicle;
        this->floorId = floorId;
        this->spotId = spotId;
        this->paymentStatus = status;
    }

    string getTicketId() const {
        return ticketId;
    }
    void setTicketId(const string& id) {
        ticketId = id;
    }

    time_t getEntryTime() const {
        return entryTime;
    }
    void setEntryTime(time_t time) {
        entryTime = time;
    }

    Vehicle* getVehicle() const {
        return vehicle;
    }
    void setVehicle(Vehicle* v) {
        vehicle = v;
    }

    string getFloorId() const {
        return floorId;
    }
    void setFloorId(const string& id) {
        floorId = id;
    }

    string getSpotId() const {
        return spotId;
    }
    void setSpotId(const string& id) {
        spotId = id;
    }

    PaymentStatus getPaymentStatus() const {
        return paymentStatus;
    }
    void setPaymentStatus(PaymentStatus status) {
        paymentStatus = status;
    }

    class Builder {
    private:
        string ticketId_;
        time_t entryTime_;
        Vehicle* vehicle_ = nullptr;
        string floorId_;
        string spotId_;
        PaymentStatus paymentStatus_ = PaymentStatus::PENDING;

    public:
        Builder& ticketId(string id) {
            ticketId_ = id;
            return *this;
        }
        Builder& entryTime(time_t time) {
            entryTime_ = time;
            return *this;
        }
        Builder& vehicle(Vehicle* v) {
            vehicle_ = v;
            return *this;
        }
        Builder& floorId(string id) {
            floorId_ = id;
            return *this;
        }
        Builder& spotId(string id) {
            spotId_ = id;
            return *this;
        }
        Builder& paymentStatus(PaymentStatus status) {
            paymentStatus_ = status;
            return *this;
        }
        Ticket build() {
            return Ticket(ticketId_, entryTime_, vehicle_, floorId_, spotId_, paymentStatus_);
        }
    };

    static Builder builder() {
        return Builder();
    }
};

#endif // TICKET_H
