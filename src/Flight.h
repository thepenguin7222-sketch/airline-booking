#pragma once
#include <string>
#include <set>

class Flight {
private:
    std::string flightNo;
    std::string origin;
    std::string destination;
    std::string departureTime;
    int totalSeats;
    std::set<std::string> bookedSeats;

public:
    Flight() = default;
    Flight(const std::string& no, const std::string& orig,
           const std::string& dest, const std::string& time, int seats);

    bool bookSeat(const std::string& seatNo);
    bool cancelSeat(const std::string& seatNo);
    void displayInfo() const;

    int getAvailableSeats() const { return totalSeats - (int)bookedSeats.size(); }
    std::string getFlightNo() const { return flightNo; }
    std::string getOrigin() const { return origin; }
    std::string getDestination() const { return destination; }
    std::string getDepartureTime() const { return departureTime; }
    bool isSeatAvailable(const std::string& seat) const;
};
