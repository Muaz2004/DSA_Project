#include <iostream>
#include <cstdlib>   // For rand()
#include <iomanip>  // For setw()
#include "airline.h"

using namespace std;

void bookTicket(int flightID, string passengerName)
{
    Flight *temp = head;
    while (temp != NULL && temp->flightID != flightID)
    {
        temp = temp->next;
    }

    if (temp == NULL)
    {
        cout << "Flight not found.\n";
        return;
    }

    if (temp->bookedCount >= temp->capacity)
    {
        cout << "Error: Flight is FULL.\n";
        return;
    }

    Passenger *newPass = new Passenger();
    newPass->ticketID = rand() % 9000 + 1000;
    newPass->name = passengerName;
    newPass->next = temp->passengerHead;
    temp->passengerHead = newPass;

    temp->bookedCount++;
    cout << " >> Success! Ticket #" << newPass->ticketID << " booked for " << passengerName << ".\n";
}

void cancelTicket(int flightID, int ticketID)
{
    Flight *temp = head;
    while (temp != NULL && temp->flightID != flightID)
    {
        temp = temp->next;
    }

    if (temp == NULL)
    {
        cout << "Flight not found.\n";
        return;
    }

    Passenger *pTemp = temp->passengerHead;
    Passenger *pPrev = NULL;

    while (pTemp != NULL && pTemp->ticketID != ticketID)
    {
        pPrev = pTemp;
        pTemp = pTemp->next;
    }

    if (pTemp == NULL)
    {
        cout << "Ticket ID not found.\n";
        return;
    }

    if (pPrev == NULL)
    {
        temp->passengerHead = pTemp->next;
    }
    else
    {
        pPrev->next = pTemp->next;
    }

    delete pTemp;
    temp->bookedCount--;
    cout << " >> Ticket " << ticketID << " cancelled successfully.\n";
}

void viewPassengers(int flightID)
{
    Flight *temp = head;
    while (temp != NULL && temp->flightID != flightID)
    {
        temp = temp->next;
    }

    if (temp == NULL)
    {
        cout << "Flight not found.\n";
        return;
    }

    cout << "\n--- Passenger List for Flight " << flightID << " (" << temp->source << " -> " << temp->destination << ") ---\n";
    Passenger *p = temp->passengerHead;
    if (p == NULL)
        cout << " [No passengers booked yet]\n";

    while (p != NULL)
    {
        cout << " > Ticket ID: " << p->ticketID << " | Name: " << p->name << endl;
        p = p->next;
    }
    cout << "-----------------------------------------------\n";
}

void viewAllPassengers()
{
    Flight *temp = head;
    bool foundAny = false;
    cout << "\n========== SYSTEM-WIDE PASSENGER LIST ==========\n";

    while (temp != NULL)
    {
        Passenger *p = temp->passengerHead;
        while (p != NULL)
        {
            cout << " Flight " << temp->flightID << ": "
                 << left << setw(20) << p->name
                 << " (Ticket: " << p->ticketID << ")" << endl;
            foundAny = true;
            p = p->next;
        }
        temp = temp->next;
    }

    if (!foundAny)
        cout << " No passengers found in the entire system.\n";
    cout << "================================================\n";
}

void trackPassenger(int ticketID)
{
    Flight *temp = head;
    bool found = false;

    cout << "\n >> Tracking Ticket ID #" << ticketID << "...\n";

    while (temp != NULL)
    {
        Passenger *p = temp->passengerHead;
        while (p != NULL)
        {
            if (p->ticketID == ticketID)
            {
                cout << "Match Found!\n";
                cout << " - Passenger: " << p->name << endl;
                cout << " - Flight: " << temp->flightID << endl;
                cout << " - Route: " << temp->source << " -> " << temp->destination << endl;
                cout << " - Time/Price: $" << temp->price << endl;
                found = true;
                return;
            }
            p = p->next;
        }
        temp = temp->next;
    }

    if (!found)
        cout << "Ticket ID not found in any active flight.\n";
}
