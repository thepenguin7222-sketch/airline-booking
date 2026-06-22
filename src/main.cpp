#include "BookingSystem.h"
#include <iostream>
#include <string>
#include <limits>

const std::string SAVE_FILE = "bookings.txt";

void clearScreen() {
    std::cout << "\033[2J\033[1;1H";
}

void pressEnter() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void printHeader() {
    std::cout << "╔═══════════════════════════════════════╗\n";
    std::cout << "║     Airline Booking System  v1.0      ║\n";
    std::cout << "╚═══════════════════════════════════════╝\n\n";
}

void bookingMenu(BookingSystem& sys) {
    std::string passport, name, flightNo, seat;
    int classChoice;
    std::cout << "\n  [1] Economy   [2] Business\n  Choice: ";
    std::cin >> classChoice;

    std::cout << "  Passport No: "; std::cin >> passport;
    std::cin.ignore();
    std::cout << "  Full Name  : "; std::getline(std::cin, name);
    std::cout << "  Flight No  : "; std::cin >> flightNo;
    std::cout << "  Seat No    : "; std::cin >> seat;

    if (classChoice == 1) {
        char mealChoice;
        int baggage;
        std::cout << "  Include meal? (y/n): "; std::cin >> mealChoice;
        std::cout << "  Baggage (kg): "; std::cin >> baggage;
        sys.bookEconomy(passport, name, flightNo, seat, mealChoice=='y', baggage);
    } else {
        char loungeChoice;
        std::cout << "  Lounge access? (y/n): "; std::cin >> loungeChoice;
        sys.bookBusiness(passport, name, flightNo, seat, loungeChoice=='y', 1);
    }
}

void cancelMenu(BookingSystem& sys) {
    std::string ticketID;
    std::cout << "\n  Ticket ID to cancel: "; std::cin >> ticketID;
    sys.cancelTicket(ticketID);
}

void searchMenu(BookingSystem& sys) {
    std::string passport;
    std::cout << "\n  Passport No: "; std::cin >> passport;
    sys.listPassengerTickets(passport);
}

int main() {
    BookingSystem sys;
    sys.initSampleFlights();
    sys.loadFromFile(SAVE_FILE);

    int choice = 0;
    while (true) {
        clearScreen();
        printHeader();
        std::cout << "  1. View all flights\n";
        std::cout << "  2. Book a ticket\n";
        std::cout << "  3. Cancel a ticket\n";
        std::cout << "  4. View all tickets\n";
        std::cout << "  5. Search by passport\n";
        std::cout << "  6. Save & Exit\n";
        std::cout << "\n  Choice: ";
        std::cin >> choice;

        clearScreen();
        printHeader();
        switch (choice) {
            case 1: sys.listFlights(); break;
            case 2: sys.listFlights(); bookingMenu(sys); break;
            case 3: sys.listAllTickets(); cancelMenu(sys); break;
            case 4: sys.listAllTickets(); break;
            case 5: searchMenu(sys); break;
            case 6:
                sys.saveToFile(SAVE_FILE);
                std::cout << "\nGoodbye!\n";
                return 0;
            default:
                std::cout << "  Invalid choice.\n";
        }
        pressEnter();
    }
}
