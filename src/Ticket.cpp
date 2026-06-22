#include "Ticket.h"
#include <iostream>
#include <iomanip>

Ticket::Ticket(const std::string& id, const std::string& fNo,
               const std::string& name, double p)
    : ticketID(id), flightNo(fNo), passengerName(name), price(p), cancelled(false) {}

void Ticket::displayInfo() const {
    std::cout << "┌─────────────────────────────────────┐\n";
    std::cout << "│ Ticket ID : " << std::left << std::setw(24) << ticketID << "│\n";
    std::cout << "│ Flight    : " << std::setw(24) << flightNo   << "│\n";
    std::cout << "│ Passenger : " << std::setw(24) << passengerName << "│\n";
    std::cout << "│ Price     : $" << std::setw(23) << std::fixed << std::setprecision(2) << price << "│\n";
    std::cout << "│ Status    : " << std::setw(24) << (cancelled ? "Cancelled" : "Active") << "│\n";
    std::cout << "└─────────────────────────────────────┘\n";
}

void Ticket::cancel() {
    cancelled = true;
    std::cout << "[OK] Ticket " << ticketID << " has been cancelled.\n";
}

std::string Ticket::toFileString() const {
    return getType() + "," + ticketID + "," + flightNo + "," +
           passengerName + "," + std::to_string(price) + "," +
           (cancelled ? "1" : "0");
}
