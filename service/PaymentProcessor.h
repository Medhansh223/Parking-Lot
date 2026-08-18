#ifndef PAYMENT_PROCESSOR_H
#define PAYMENT_PROCESSOR_H

#include "../strategy/payment/PaymentStrategy.h"
#include "../model/Ticket.h"
#include <iostream>

using namespace std;

class PaymentProcessor {
private:
    PaymentStrategy* strategy;

public:
    PaymentProcessor(PaymentStrategy* strategy) {
        this->strategy = strategy;
    }

    bool pay(Ticket& ticket, double amount) {
        bool success = strategy->processPayment(ticket, amount);
        if (success) {
            ticket.setPaymentStatus(PaymentStatus::SUCCESS);
        } else {
            ticket.setPaymentStatus(PaymentStatus::FAILED);
            cout << "Payment failed for ticket: " << ticket.getTicketId() << endl;
        }
        return success;
    }
};

#endif // PAYMENT_PROCESSOR_H
