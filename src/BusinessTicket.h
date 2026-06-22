#pragma once
#include "Ticket.h"

class BusinessTicket : public Ticket {
private:
    bool loungeAccess;
    int priorityBoarding;

public:
    BusinessTicket(const std::string& id, const std::string& fNo,
                   const std::string& name, double p,
                   bool lounge = true, int priority = 1);

    void displayInfo() const override;
    std::string getType() const override { return "Business"; }
    std::string toFileString() const override;

    bool getLoungeAccess() const { return loungeAccess; }
    int getPriority() const { return priorityBoarding; }
};
