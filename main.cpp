#include <iostream>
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

    delete car;

    return 0;
}
