#include "Passenger.h"
#include <iostream>
#include <algorithm>

Passenger::Passenger(const std::string& n, const std::string& passport)
    : name(n), passportNo(passport) {}

void Passenger::addTicket(const std::string& ticketID) {
    ticketIDs.push_back(ticketID);
}

void Passenger::removeTicket(const std::string& ticketID) {
    ticketIDs.erase(std::remove(ticketIDs.begin(), ticketIDs.end(), ticketID), ticketIDs.end());
}

void Passenger::displayBookings() const {
    std::cout << "Passenger: " << name << " (Passport: " << passportNo << ")\n";
    if (ticketIDs.empty()) {
        std::cout << "  No bookings.\n";
        return;
    }
    for (const auto& id : ticketIDs)
        std::cout << "  - Ticket: " << id << "\n";
}
