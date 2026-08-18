#ifndef UPI_PAYMENT_H
#define UPI_PAYMENT_H

#include "PaymentStrategy.h"
#include <iostream>

using namespace std;

class UpiPayment : public PaymentStrategy {
public:
    bool processPayment(Ticket& ticket, double amount) override {
        cout << "Paid" << amount << " for ticket " << ticket.getTicketId() << " via UPI." << endl;
        return true;
    }
};

#endif // UPI_PAYMENT_H
