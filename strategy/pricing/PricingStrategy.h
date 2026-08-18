#ifndef PRICING_STRATEGY_H
#define PRICING_STRATEGY_H

#include <ctime>
#include "../../enums/VehicleType.h"

using namespace std;

class PricingStrategy {
public:
    virtual double calculateFee(VehicleType type,
                                time_t entryTime,
                                time_t exitTime) = 0;
    virtual ~PricingStrategy() {}
};

#endif // PRICING_STRATEGY_H
