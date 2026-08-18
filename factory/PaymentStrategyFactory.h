#ifndef PAYMENT_STRATEGY_FACTORY_H
#define PAYMENT_STRATEGY_FACTORY_H

#include "../strategy/payment/PaymentStrategy.h"
#include "../strategy/payment/CashPayment.h"
#include "../strategy/payment/UpiPayment.h"
#include "../strategy/payment/CardPayment.h"
#include "../enums/PaymentMode.h"

using namespace std;

class PaymentStrategyFactory {
public:
    PaymentStrategy* get(PaymentMode mode) {
        switch (mode) {
            case PaymentMode::CASH:
                return new CashPayment();
            case PaymentMode::UPI:
                return new UpiPayment();
            case PaymentMode::CARD:
                return new CardPayment();
        }
        return nullptr;
    }
};

#endif // PAYMENT_STRATEGY_FACTORY_H
