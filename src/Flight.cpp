#include "Flight.h"
#include <iostream>
#include <iomanip>

Flight::Flight(const std::string& no, const std::string& orig,
               const std::string& dest, const std::string& time, int seats)
    : flightNo(no), origin(orig), destination(dest),
      departureTime(time), totalSeats(seats) {}

bool Flight::bookSeat(const std::string& seatNo) {
    if (bookedSeats.count(seatNo)) return false;
    bookedSeats.insert(seatNo);
    return true;
}

bool Flight::cancelSeat(const std::string& seatNo) {
    return bookedSeats.erase(seatNo) > 0;
}

bool Flight::isSeatAvailable(const std::string& seat) const {
    return bookedSeats.find(seat) == bookedSeats.end();
}

void Flight::displayInfo() const {
    std::cout << "  " << std::left << std::setw(10) << flightNo
              << std::setw(12) << origin
              << std::setw(12) << destination
              << std::setw(18) << departureTime
              << "Seats: " << getAvailableSeats() << "/" << totalSeats << "\n";
}
