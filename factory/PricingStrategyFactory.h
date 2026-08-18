#ifndef PRICING_STRATEGY_FACTORY_H
#define PRICING_STRATEGY_FACTORY_H

#include "../strategy/pricing/PricingStrategy.h"
#include "../strategy/pricing/TimeBasedPricing.h"
#include "../strategy/pricing/EventBasedPricing.h"
#include "../enums/PricingStrategyType.h"

using namespace std;

class PricingStrategyFactory {
public:
    PricingStrategy* get(PricingStrategyType type) {
        switch (type) {
            case PricingStrategyType::TIME_BASED:
                return new TimeBasedPricing();
            case PricingStrategyType::EVENT_BASED:
                return new EventBasedPricing();
        }
        return nullptr;
    }
};

#endif // PRICING_STRATEGY_FACTORY_H
