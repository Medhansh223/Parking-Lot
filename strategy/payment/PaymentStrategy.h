#ifndef PAYMENT_STRATEGY_H
#define PAYMENT_STRATEGY_H

#include "../../model/Ticket.h"

using namespace std;

class PaymentStrategy {
public:
    virtual bool processPayment(Ticket& ticket, double amount) = 0;
    virtual ~PaymentStrategy() {}
};

#endif // PAYMENT_STRATEGY_H
