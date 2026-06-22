#include "BusinessTicket.h"
#include <iostream>
#include <iomanip>

BusinessTicket::BusinessTicket(const std::string& id, const std::string& fNo,
                               const std::string& name, double p,
                               bool lounge, int priority)
    : Ticket(id, fNo, name, p), loungeAccess(lounge), priorityBoarding(priority) {}

void BusinessTicket::displayInfo() const {
    std::cout << "┌─────────────────────────────────────┐\n";
    std::cout << "│ [Business Class Ticket]  ★           │\n";
    std::cout << "│ Ticket ID : " << std::left << std::setw(24) << ticketID << "│\n";
    std::cout << "│ Flight    : " << std::setw(24) << flightNo   << "│\n";
    std::cout << "│ Passenger : " << std::setw(24) << passengerName << "│\n";
    std::cout << "│ Price     : $" << std::setw(23) << std::fixed << std::setprecision(2) << price << "│\n";
    std::cout << "│ Lounge    : " << std::setw(24) << (loungeAccess ? "Yes" : "No") << "│\n";
    std::cout << "│ Priority  : " << std::setw(24) << priorityBoarding << "│\n";
    std::cout << "│ Status    : " << std::setw(24) << (cancelled ? "Cancelled" : "Active") << "│\n";
    std::cout << "└─────────────────────────────────────┘\n";
}

std::string BusinessTicket::toFileString() const {
    return Ticket::toFileString() + "," +
           (loungeAccess ? "1" : "0") + "," + std::to_string(priorityBoarding);
}
