#pragma once
#include "Ticket.h"

class EconomyTicket : public Ticket {
private:
    bool hasMeal;
    int baggageKg;

public:
    EconomyTicket(const std::string& id, const std::string& fNo,
                  const std::string& name, double p,
                  bool meal = false, int baggage = 20);

    void displayInfo() const override;
    std::string getType() const override { return "Economy"; }
    std::string toFileString() const override;

    bool getHasMeal() const { return hasMeal; }
    int getBaggageKg() const { return baggageKg; }
};
