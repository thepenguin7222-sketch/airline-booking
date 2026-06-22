#pragma once
#include "Ticket.h"
#include "EconomyTicket.h"
#include "BusinessTicket.h"
#include "Flight.h"
#include "Passenger.h"
#include <vector>
#include <map>
#include <memory>
#include <string>

class BookingSystem {
private:
    std::vector<std::unique_ptr<Ticket>> tickets;
    std::map<std::string, Flight> flights;
    std::map<std::string, Passenger> passengers;
    int ticketCounter;

    std::string generateTicketID();

public:
    BookingSystem();

    void initSampleFlights();
    void listFlights() const;

    bool bookEconomy(const std::string& passportNo, const std::string& name,
                     const std::string& flightNo, const std::string& seat,
                     bool meal, int baggage);
    bool bookBusiness(const std::string& passportNo, const std::string& name,
                      const std::string& flightNo, const std::string& seat,
                      bool lounge, int priority);
    bool cancelTicket(const std::string& ticketID);

    void listAllTickets() const;
    void listPassengerTickets(const std::string& passportNo) const;

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};
