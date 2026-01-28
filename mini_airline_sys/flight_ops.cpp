#include <iostream>
#include <iomanip>
#include <algorithm> // For swap usage
#include "airline.h"

using namespace std;

// Define the global head for the flights list
Flight *head = NULL;

void addFlight(int id, string src, string dest, double pr, int cap)
{
    Flight *checker = head;
    while (checker != NULL)
    {
        if (checker->flightID == id)
        {
            cout << "Error: Flight ID " << id << " already exists!\n";
            return;
        }
        checker = checker->next;
    }

    Flight *newFlight = new Flight();
    newFlight->flightID = id;
    newFlight->source = src;
    newFlight->destination = dest;
    newFlight->price = pr;
    newFlight->capacity = cap;
    newFlight->bookedCount = 0;
    newFlight->passengerHead = NULL;
    newFlight->next = NULL;
    newFlight->prev = NULL;

    if (head == NULL)
    {
        head = newFlight;
    }
    else
    {
        Flight *temp = head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = newFlight;
        newFlight->prev = temp;
    }
    cout << " >> Flight " << id << " (" << src << " -> " << dest << ") added successfully.\n";
}

void removeFlight(int id)
{
    if (head == NULL)
    {
        cout << "List is empty.\n";
        return;
    }

    Flight *temp = head;
    while (temp != NULL && temp->flightID != id)
    {
        temp = temp->next;
    }

    if (temp == NULL)
    {
        cout << "Flight ID not found.\n";
        return;
    }

    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    if (temp->next != NULL)
        temp->next->prev = temp->prev;
    if (temp == head)
        head = temp->next;

    Passenger *pTemp = temp->passengerHead;
    while (pTemp != NULL)
    {
        Passenger *toDelete = pTemp;
        pTemp = pTemp->next;
        delete toDelete;
    }

    delete temp;
    cout << " >> Flight " << id << " removed successfully.\n";
}


void displayFlights()
{
    if (head == NULL)
    {
        cout << "No flights available.\n";
        return;
    }
    cout << "\n======================== AVAILABLE FLIGHTS ========================\n";
    cout << left << setw(8) << "ID"
         << setw(18) << "Source"
         << setw(18) << "Destination"
         << setw(10) << "Price"
         << setw(20) << "Seats (Open/Total)" << endl;
    cout << "-------------------------------------------------------------------\n";

    Flight *temp = head;
    while (temp != NULL)
    {
        int available = temp->capacity - temp->bookedCount;
        cout << left << setw(8) << temp->flightID
             << setw(18) << temp->source
             << setw(18) << temp->destination
             << "$" << setw(9) << temp->price
             << available << " / " << temp->capacity << endl;
        temp = temp->next;
    }
    cout << "===================================================================\n";
}


void sortFlights(int criteria)
{
    if (head == NULL)
        return;

    bool swapped;
    Flight *ptr1;
    Flight *lptr = NULL;

    do
    {
        swapped = false;
        ptr1 = head;

        while (ptr1->next != lptr)
        {
            bool shouldSwap = false;
            switch (criteria)
            {
            case 1:
                if (ptr1->flightID > ptr1->next->flightID)
                    shouldSwap = true;
                break;
            case 2:
                if (ptr1->price > ptr1->next->price)
                    shouldSwap = true;
                break;
            case 3:
                if (ptr1->source > ptr1->next->source)
                    shouldSwap = true;
                break;
            case 4:
                if (ptr1->destination > ptr1->next->destination)
                    shouldSwap = true;
                break;
            case 5:
                int avail1 = ptr1->capacity - ptr1->bookedCount;
                int avail2 = ptr1->next->capacity - ptr1->next->bookedCount;
                if (avail1 < avail2)
                    shouldSwap = true;
                break;
            }

            if (shouldSwap)
            {
                swap(ptr1->flightID, ptr1->next->flightID);
                swap(ptr1->source, ptr1->next->source);
                swap(ptr1->destination, ptr1->next->destination);
                swap(ptr1->price, ptr1->next->price);
                swap(ptr1->capacity, ptr1->next->capacity);
                swap(ptr1->bookedCount, ptr1->next->bookedCount);
                swap(ptr1->passengerHead, ptr1->next->passengerHead);
                swapped = true;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    cout << " >> Flights sorted successfully.\n";
}
