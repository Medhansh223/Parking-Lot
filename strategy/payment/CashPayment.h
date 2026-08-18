#ifndef CASH_PAYMENT_H
#define CASH_PAYMENT_H

#include "PaymentStrategy.h"
#include <iostream>

using namespace std;

class CashPayment : public PaymentStrategy {
public:
    bool processPayment(Ticket& ticket, double amount) override {
        cout << "Paid" << amount << " for ticket " << ticket.getTicketId() << " via Cash." << endl;
        return true;
    }
};

#endif // CASH_PAYMENT_H
