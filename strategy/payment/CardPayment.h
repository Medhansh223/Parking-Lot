#ifndef CARD_PAYMENT_H
#define CARD_PAYMENT_H

#include "PaymentStrategy.h"
#include <iostream>

using namespace std;

class CardPayment : public PaymentStrategy {
public:
    bool processPayment(Ticket& ticket, double amount) override {
        cout << "Paid" << amount << " for ticket " << ticket.getTicketId() << " via Card." << endl;
        return true;
    }
};

#endif // CARD_PAYMENT_H
