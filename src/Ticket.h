#pragma once
#include <string>

class Ticket {
protected:
    std::string ticketID;
    std::string flightNo;
    std::string passengerName;
    double price;
    bool cancelled;

public:
    Ticket(const std::string& id, const std::string& fNo,
           const std::string& name, double p);
    virtual ~Ticket() = default;

    virtual void displayInfo() const;
    virtual std::string getType() const { return "Ticket"; }
    virtual std::string toFileString() const;

    void cancel();
    bool isCancelled() const { return cancelled; }
    std::string getTicketID() const { return ticketID; }
    std::string getFlightNo() const { return flightNo; }
    std::string getPassengerName() const { return passengerName; }
    double getPrice() const { return price; }
};
