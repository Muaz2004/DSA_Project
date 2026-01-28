#ifndef AIRLINE_H
#define AIRLINE_H

#include <string>

using namespace std;

// DATA STRUCTURES
struct Passenger
{
    int ticketID;
    string name;
    Passenger *next;
};

struct Flight
{
    int flightID;
    string source;
    string destination;
    double price;
    int capacity;
    int bookedCount;

    Passenger *passengerHead;
    Flight *next;
    Flight *prev;
};

// Global head
extern Flight *head;

// UTILITIES
void pauseAndWait();
string toLowerCase(string str);

// FLIGHT MANAGEMENT
void addFlight(int id, string src, string dest, double pr, int cap);
void removeFlight(int id);
void displayFlights();
void sortFlights(int criteria);

// BOOKING & PASSENGER
void bookTicket(int flightID, string passengerName);
void cancelTicket(int flightID, int ticketID);
void viewPassengers(int flightID);
void viewAllPassengers();
void trackPassenger(int ticketID);

// SEARCH & ALGORITHMS
void searchFlightByCity(string city);
void searchFlightByRoute(string src, string dest);

#endif // AIRLINE_H
