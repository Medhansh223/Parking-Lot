#include <iostream>
#include <thread>
#include "enums/VehicleType.h"
#include "enums/PricingStrategyType.h"
#include "enums/PaymentMode.h"
#include "factory/VehicleFactory.h"
#include "factory/PricingStrategyFactory.h"
#include "model/EntryGate.h"
#include "model/ExitGate.h"
#include "model/ParkingFloor.h"
#include "model/ParkingSpot.h"
#include "service/ParkingLot.h"
#include "utils/DateTimeParser.h"

using namespace std;

int main() {
    ParkingLot lot;
    EntryGate entryGate("EG1", &lot);
    ExitGate exitGate("XG1", &lot);

    PricingStrategyFactory pricingFactory;
    lot.setPricingStrategy(pricingFactory.get(PricingStrategyType::EVENT_BASED));

    ParkingFloor floor1("Floor1");
    floor1.addSpot(ParkingSpot("F1S1", VehicleType::BIKE));
    floor1.addSpot(ParkingSpot("F1S2", VehicleType::CAR));
    floor1.addSpot(ParkingSpot("F1S3", VehicleType::TRUCK));
    floor1.addSpot(ParkingSpot("F1S4", VehicleType::CAR));
    lot.addFloor(floor1);

    cout << "--------------------------" << endl;

    VehicleFactory vehicleFactory;
    Vehicle* car = vehicleFactory.create("KA01AB1234", VehicleType::CAR);

    DateTimeParser dtParser;
    auto entryTime = dtParser.parse("21 May 7:30 AM 2025");
    Ticket ticket = entryGate.parkVehicle(car, entryTime);

    cout << "--------------------------" << endl;

    lot.printStatus();

    cout << "--------------------------" << endl;

    auto exitTime = dtParser.parse("21 May 1:15 PM 2025");
    exitGate.unparkVehicle(ticket.getTicketId(), exitTime, PaymentMode::UPI);

    cout << "--------------------------" << endl;

    lot.printStatus();

    cout << "--- Concurrency Simulation ---" << endl;

    // Create two bikes trying to park concurrently
    Vehicle* bike1 = vehicleFactory.create("MH12AB1111", VehicleType::BIKE);
    Vehicle* bike2 = vehicleFactory.create("MH12CD2222", VehicleType::BIKE);
    auto bikeEntryTime = dtParser.parse("22 May 10:00 AM 2025");

    Ticket ticket1;
    Ticket ticket2;

    // Start concurrent park operations
    thread t1([&]() {
        ticket1 = entryGate.parkVehicle(bike1, bikeEntryTime);
    });
    thread t2([&]() {
        ticket2 = entryGate.parkVehicle(bike2, bikeEntryTime);
    });

    t1.join(); // wait for the threads to finish.
    t2.join();

    lot.printStatus();
    auto bikeexitTime = dtParser.parse("22 May 12:00 PM 2025");
    if(ticket1.getTicketId() != "") {
        exitGate.unparkVehicle(ticket1.getTicketId(), bikeexitTime, PaymentMode::UPI);
    }
    else {
        exitGate.unparkVehicle(ticket2.getTicketId(), bikeexitTime, PaymentMode::UPI);
    }

    delete car;
    delete bike1;
    delete bike2;

    return 0;
}
