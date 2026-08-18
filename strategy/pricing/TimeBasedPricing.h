#ifndef TIME_BASED_PRICING_H
#define TIME_BASED_PRICING_H

#include "PricingStrategy.h"
#include <cmath>
#include <ctime>
#include <stdexcept>

using namespace std;

class TimeBasedPricing : public PricingStrategy {
private:
    bool isPeak(int hour) const {
        return hour >= 8 && hour <= 17;
    }

    int getHour(time_t t) const {
        tm tm_val;
        localtime_r(&t, &tm_val);
        return tm_val.tm_hour;
    }

public:
    double calculateFee(VehicleType type, time_t entryTime, time_t exitTime) override {
        if (exitTime < entryTime) {
            throw invalid_argument("Exit time before entry time");
        }

        double durationSeconds = exitTime - entryTime;
        long totalHours = ceil(durationSeconds / 3600.0);

        int entryHour = getHour(entryTime);
        int peakHours = 0;
        int nonPeakHours = 0;

        // Iterate hour-by-hour using simple modular math
        for (int i = 0; i < totalHours; i++) {
            int currentHour = (entryHour + i) % 24;
            if (isPeak(currentHour)) {
                peakHours++;
            } else {
                nonPeakHours++;
            }
        }

        double peakRate = 0.0;
        double nonPeakRate = 0.0;

        switch (type) {
            case VehicleType::CAR:
                peakRate = 30.0;
                nonPeakRate = 20.0;
                break;
            case VehicleType::BIKE:
                peakRate = 15.0;
                nonPeakRate = 10.0;
                break;
            case VehicleType::TRUCK:
                peakRate = 50.0;
                nonPeakRate = 30.0;
                break;
        }

        return peakHours * peakRate + nonPeakHours * nonPeakRate;
    }
};

#endif // TIME_BASED_PRICING_H
