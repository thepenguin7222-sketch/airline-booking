#include "BookingSystem.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

BookingSystem::BookingSystem() : ticketCounter(1000) {}

std::string BookingSystem::generateTicketID() {
    return "TK" + std::to_string(++ticketCounter);
}

void BookingSystem::initSampleFlights() {
    flights["CI101"] = Flight("CI101", "TPE", "NRT", "2026-07-01 08:00", 180);
    flights["CI202"] = Flight("CI202", "TPE", "HKG", "2026-07-02 10:30", 150);
    flights["BR305"] = Flight("BR305", "TPE", "LAX", "2026-07-03 23:00", 300);
    flights["JL410"] = Flight("JL410", "NRT", "SIN", "2026-07-05 14:00", 200);
}

void BookingSystem::listFlights() const {
    std::cout << "\n  " << std::left
              << std::setw(10) << "Flight"
              << std::setw(12) << "From"
              << std::setw(12) << "To"
              << std::setw(18) << "Departure"
              << "Seats\n";
    std::cout << "  " << std::string(60, '-') << "\n";
    for (const auto& [no, f] : flights)
        f.displayInfo();
}

bool BookingSystem::bookEconomy(const std::string& passportNo, const std::string& name,
                                const std::string& flightNo, const std::string& seat,
                                bool meal, int baggage) {
    auto it = flights.find(flightNo);
    if (it == flights.end()) {
        std::cout << "[ERR] Flight not found.\n"; return false;
    }
    if (!it->second.bookSeat(seat)) {
        std::cout << "[ERR] Seat already taken.\n"; return false;
    }
    std::string id = generateTicketID();
    double price = 3500.0 + (meal ? 300.0 : 0) + baggage * 50.0;
    tickets.push_back(std::make_unique<EconomyTicket>(id, flightNo, name, price, meal, baggage));

    if (!passengers.count(passportNo))
        passengers.emplace(passportNo, Passenger(name, passportNo));
    passengers.at(passportNo).addTicket(id);

    std::cout << "[OK] Economy ticket booked! ID: " << id << "\n";
    return true;
}

bool BookingSystem::bookBusiness(const std::string& passportNo, const std::string& name,
                                 const std::string& flightNo, const std::string& seat,
                                 bool lounge, int priority) {
    auto it = flights.find(flightNo);
    if (it == flights.end()) {
        std::cout << "[ERR] Flight not found.\n"; return false;
    }
    if (!it->second.bookSeat(seat)) {
        std::cout << "[ERR] Seat already taken.\n"; return false;
    }
    std::string id = generateTicketID();
    double price = 15000.0 + (lounge ? 2000.0 : 0);
    tickets.push_back(std::make_unique<BusinessTicket>(id, flightNo, name, price, lounge, priority));

    if (!passengers.count(passportNo))
        passengers.emplace(passportNo, Passenger(name, passportNo));
    passengers.at(passportNo).addTicket(id);

    std::cout << "[OK] Business ticket booked! ID: " << id << "\n";
    return true;
}

bool BookingSystem::cancelTicket(const std::string& ticketID) {
    for (auto& t : tickets) {
        if (t->getTicketID() == ticketID && !t->isCancelled()) {
            t->cancel();
            auto flightIt = flights.find(t->getFlightNo());
            if (flightIt != flights.end())
                flightIt->second.cancelSeat("?");
            return true;
        }
    }
    std::cout << "[ERR] Ticket not found or already cancelled.\n";
    return false;
}

void BookingSystem::listAllTickets() const {
    if (tickets.empty()) { std::cout << "  No tickets.\n"; return; }
    for (const auto& t : tickets) t->displayInfo();
}

void BookingSystem::listPassengerTickets(const std::string& passportNo) const {
    auto it = passengers.find(passportNo);
    if (it == passengers.end()) { std::cout << "  Passenger not found.\n"; return; }
    it->second.displayBookings();
    for (const auto& id : it->second.getTicketIDs()) {
        for (const auto& t : tickets)
            if (t->getTicketID() == id) { t->displayInfo(); break; }
    }
}

void BookingSystem::saveToFile(const std::string& filename) const {
    std::ofstream ofs(filename);
    if (!ofs) { std::cout << "[ERR] Cannot open file.\n"; return; }
    for (const auto& t : tickets)
        ofs << t->toFileString() << "\n";
    std::cout << "[OK] Saved " << tickets.size() << " tickets to " << filename << "\n";
}

void BookingSystem::loadFromFile(const std::string& filename) {
    std::ifstream ifs(filename);
    if (!ifs) return;
    std::string line;
    while (std::getline(ifs, line)) {
        std::istringstream ss(line);
        std::string type, id, fNo, name, priceStr, cancelStr;
        std::getline(ss, type, ',');
        std::getline(ss, id, ',');
        std::getline(ss, fNo, ',');
        std::getline(ss, name, ',');
        std::getline(ss, priceStr, ',');
        std::getline(ss, cancelStr, ',');
        double price = std::stod(priceStr);
        bool cancelled = (cancelStr == "1");
        if (type == "Economy") {
            std::string mealStr, bagStr;
            std::getline(ss, mealStr, ',');
            std::getline(ss, bagStr, ',');
            auto t = std::make_unique<EconomyTicket>(id, fNo, name, price,
                        mealStr == "1", std::stoi(bagStr));
            if (cancelled) t->cancel();
            tickets.push_back(std::move(t));
        } else if (type == "Business") {
            std::string loungeStr, priStr;
            std::getline(ss, loungeStr, ',');
            std::getline(ss, priStr, ',');
            auto t = std::make_unique<BusinessTicket>(id, fNo, name, price,
                        loungeStr == "1", std::stoi(priStr));
            if (cancelled) t->cancel();
            tickets.push_back(std::move(t));
        }
        // update ticketCounter
        if (id.size() > 2) {
            int num = std::stoi(id.substr(2));
            if (num > ticketCounter) ticketCounter = num;
        }
    }
    std::cout << "[OK] Loaded " << tickets.size() << " tickets from " << filename << "\n";
}
