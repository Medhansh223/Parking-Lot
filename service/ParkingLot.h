#ifndef PARKING_LOT_H
#define PARKING_LOT_H

#include <unordered_map>
#include <string>
#include <mutex>
#include <iostream>
#include <ctime>
#include "../model/ParkingFloor.h"
#include "../model/Ticket.h"
#include "../strategy/pricing/PricingStrategy.h"
#include "../enums/PaymentMode.h"
#include "../factory/PricingStrategyFactory.h"
#include "../factory/PaymentStrategyFactory.h"
#include "PaymentProcessor.h"

using namespace std;

class ParkingLot {
private:
    unordered_map<string, ParkingFloor> floors;
    unordered_map<string, Ticket> activeTickets;
    PricingStrategy* pricingStrategy;
    mutable mutex lotMutex;
    int ticketCounter = 0; // Simple incrementing counter for ticket IDs

    string generateTicketId() {
        return "TICKET-" + to_string(++ticketCounter);
    }

public:
    ParkingLot() {
        PricingStrategyFactory pricingFactory;
        pricingStrategy = pricingFactory.get(PricingStrategyType::TIME_BASED);
    }
    ~ParkingLot() {
        delete pricingStrategy;
    }

    void addFloor(const ParkingFloor& floor) {
        lock_guard<mutex> lock(lotMutex);
        floors.insert({floor.getId(), floor});
    }

    void setPricingStrategy(PricingStrategy* strategy) {
        lock_guard<mutex> lock(lotMutex);
        delete pricingStrategy;
        pricingStrategy = strategy;
    }

    Ticket parkVehicle(Vehicle* vehicle, time_t entryTime) {
        lock_guard<mutex> lock(lotMutex);
        for (auto& pair : floors) {
            ParkingFloor& floor = pair.second;
            ParkingSpot* spot = floor.findAvailableSpot(vehicle->getType());

            if (spot != nullptr) {
                string ticketId = generateTicketId();
                Ticket ticket = Ticket::builder()
                        .ticketId(ticketId)
                        .entryTime(entryTime)
                        .vehicle(vehicle)
                        .floorId(floor.getId())
                        .spotId(spot->getId())
                        .build();

                activeTickets.insert({ticketId, ticket});
                cout << "Vehicle parked. Ticket: " << ticketId << endl;
                return ticket;
            }
        }

        cout << "No spot available for vehicle type: " << to_string(vehicle->getType()) << endl;
        return Ticket();
    }

    void unparkVehicle(const string& ticketId, time_t exitTime, PaymentMode paymentMode) {
        lock_guard<mutex> lock(lotMutex);
        auto it = activeTickets.find(ticketId);
        if (it == activeTickets.end()) {
            cout << "Invalid ticket ID." << endl;
            return;
        }

        Ticket& ticket = it->second;
        double fee = pricingStrategy->calculateFee(
                ticket.getVehicle()->getType(),
                ticket.getEntryTime(),
                exitTime
        );

        PaymentStrategyFactory paymentFactory;
        auto strategy = paymentFactory.get(paymentMode);
        PaymentProcessor processor(strategy);
        bool paid = processor.pay(ticket, fee);
        delete strategy;

        if (!paid) {
            cout << "Vehicle cannot exit. Payment unsuccessful." << endl;
            return;
        }

        ParkingFloor& floor = floors[ticket.getFloorId()];
        auto& spots = floor.getSpots();
        ParkingSpot& spot = spots[ticket.getSpotId()];
        spot.vacate();
        activeTickets.erase(it);

        cout << "Vehicle exited. Fee charged: \u20B9" << fee << endl;
    }

    void printStatus() const {
        lock_guard<mutex> lock(lotMutex);
        for (const auto& floorPair : floors) {
            const ParkingFloor& floor = floorPair.second;
            cout << "Floor: " << floor.getId() << endl;
            for (const auto& spotPair : floor.getSpots()) {
                const ParkingSpot& spot = spotPair.second;
                cout << " Spot " << spot.getId() << " [" << to_string(spot.getAllowedType()) << "] - "
                    << (spot.isOccupied() ? "Occupied" : "Free") << endl;
            }
        }
    }
};

#endif // PARKING_LOT_H
