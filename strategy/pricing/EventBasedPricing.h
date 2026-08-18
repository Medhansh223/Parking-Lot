#ifndef EVENT_BASED_PRICING_H
#define EVENT_BASED_PRICING_H

#include "PricingStrategy.h"
#include <cmath>

using namespace std;

class EventBasedPricing : public PricingStrategy {
public:
    double calculateFee(VehicleType type, time_t entryTime, time_t exitTime) override {
        if (exitTime < entryTime) {
            throw invalid_argument("Exit time before entry time");
        }
        double durationSeconds = exitTime - entryTime;
        long hours = ceil(durationSeconds / 3600.0);

        double ratePerHour = 0.0;
        switch (type) {
            case VehicleType::CAR:
                ratePerHour = 50.0;
                break;
            case VehicleType::BIKE:
                ratePerHour = 30.0;
                break;
            case VehicleType::TRUCK:
                ratePerHour = 70.0;
                break;
        }

        return ratePerHour * hours;
    }
};

#endif // EVENT_BASED_PRICING_H
