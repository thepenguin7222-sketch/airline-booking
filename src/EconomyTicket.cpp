#include "EconomyTicket.h"
#include <iostream>
#include <iomanip>

EconomyTicket::EconomyTicket(const std::string& id, const std::string& fNo,
                             const std::string& name, double p,
                             bool meal, int baggage)
    : Ticket(id, fNo, name, p), hasMeal(meal), baggageKg(baggage) {}

void EconomyTicket::displayInfo() const {
    std::cout << "┌─────────────────────────────────────┐\n";
    std::cout << "│ [Economy Class Ticket]               │\n";
    std::cout << "│ Ticket ID : " << std::left << std::setw(24) << ticketID << "│\n";
    std::cout << "│ Flight    : " << std::setw(24) << flightNo   << "│\n";
    std::cout << "│ Passenger : " << std::setw(24) << passengerName << "│\n";
    std::cout << "│ Price     : $" << std::setw(23) << std::fixed << std::setprecision(2) << price << "│\n";
    std::cout << "│ Meal      : " << std::setw(24) << (hasMeal ? "Yes" : "No") << "│\n";
    std::cout << "│ Baggage   : " << std::setw(21) << baggageKg << " kg│\n";
    std::cout << "│ Status    : " << std::setw(24) << (cancelled ? "Cancelled" : "Active") << "│\n";
    std::cout << "└─────────────────────────────────────┘\n";
}

std::string EconomyTicket::toFileString() const {
    return Ticket::toFileString() + "," +
           (hasMeal ? "1" : "0") + "," + std::to_string(baggageKg);
}
