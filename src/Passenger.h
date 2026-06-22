#pragma once
#include <string>
#include <vector>

class Passenger {
private:
    std::string name;
    std::string passportNo;
    std::vector<std::string> ticketIDs;

public:
    Passenger(const std::string& n, const std::string& passport);

    void addTicket(const std::string& ticketID);
    void removeTicket(const std::string& ticketID);
    void displayBookings() const;

    std::string getName() const { return name; }
    std::string getPassportNo() const { return passportNo; }
    const std::vector<std::string>& getTicketIDs() const { return ticketIDs; }
};
