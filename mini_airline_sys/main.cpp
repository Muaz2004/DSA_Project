#include <iostream>
#include <limits>
#include "airline.h"

using namespace std;

int main()
{
    // 1. pre load data
    addFlight(104, "Addis Ababa", "Dubai", 15000, 200);
    addFlight(101, "Addis Ababa", "Bahir Dar", 2500, 50);
    addFlight(103, "Gondar", "Mekelle", 2700, 45);
    addFlight(102, "Addis Ababa", "Dire Dawa", 1800, 60);

    int choice;
    int id, cap, ticketId, sortChoice;
    double price;
    string dest, src, name;

    do
    {
        cout << "\n####################################\n";
        cout << "      MINI AIRLINE SYSTEM           \n";
        cout << "####################################\n";
        cout << " 1. Add Flight\n";
        cout << " 2. Remove Flight\n";
        cout << " 3. View Available Flights\n";
        cout << " 4. Book Ticket\n";
        cout << " 5. Cancel Ticket\n";
        cout << " 6. View Passenger List (By Flight)\n";
        cout << " 7. View All Passengers (System-Wide)\n";
        cout << " 8. Track Passenger (By Ticket ID)\n";
        cout << " 9. Search Flight (Smart Search)\n";
        cout << " 10. Search Flight (Source -> Dest)\n";
        cout << " 11. Sort Flights\n";
        cout << " 0. Exit\n";
        cout << "Enter choice: ";

        while (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Enter a number: ";
        }
        cin.ignore();

        switch (choice)
        {
        case 1:
            cout << "Enter Flight ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Source City: ";
            getline(cin, src);
            cout << "Enter Destination City: ";
            getline(cin, dest);
            cout << "Enter Price: ";
            cin >> price;
            cout << "Enter Capacity: ";
            cin >> cap;
            addFlight(id, src, dest, price, cap);
            pauseAndWait();
            break;
        case 2:
            cout << "Enter Flight ID to remove: ";
            cin >> id;
            removeFlight(id);
            cin.ignore();
            pauseAndWait();
            break;
        case 3:
            displayFlights();
            pauseAndWait();
            break;
        case 4:
            cout << "Enter Flight ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Passenger Name: ";
            getline(cin, name);
            bookTicket(id, name);
            pauseAndWait();
            break;
        case 5:
            cout << "Enter Flight ID: ";
            cin >> id;
            cout << "Enter Ticket ID: ";
            cin >> ticketId;
            cancelTicket(id, ticketId);
            cin.ignore();
            pauseAndWait();
            break;
        case 6:
            cout << "Enter Flight ID: ";
            cin >> id;
            viewPassengers(id);
            cin.ignore();
            pauseAndWait();
            break;
        case 7:
            viewAllPassengers();
            pauseAndWait();
            break;
        case 8:
            cout << "Enter Ticket ID to Track: ";
            cin >> ticketId;
            trackPassenger(ticketId);
            cin.ignore();
            pauseAndWait();
            break;
        case 9:
            cout << "Enter City Name (Partial name ok): ";
            getline(cin, dest);
            searchFlightByCity(dest);
            pauseAndWait();
            break;
        case 10:
            cout << "Enter Source (Partial ok): ";
            getline(cin, src);
            cout << "Enter Destination (Partial ok): ";
            getline(cin, dest);
            searchFlightByRoute(src, dest);
            pauseAndWait();
            break;
        case 11:
            cout << "\n--- SORTING OPTIONS ---\n";
            cout << " 1. By ID (Ascending)\n";
            cout << " 2. By Price (Low - High)\n";
            cout << " 3. By Source (A - Z)\n";
            cout << " 4. By Destination (A - Z)\n";
            cout << " 5. By Available Seats (High - Low)\n";
            cout << " Select sort criteria: ";
            cin >> sortChoice;
            if (sortChoice >= 1 && sortChoice <= 5)
            {
                sortFlights(sortChoice);
                displayFlights();
            }
            else
            {
                cout << "Invalid sort option.\n";
            }
            cin.ignore();
            pauseAndWait();
            break;
        case 0:
            cout << "Exiting system. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
            pauseAndWait();
        }
    } while (choice != 0);

    return 0;
}
