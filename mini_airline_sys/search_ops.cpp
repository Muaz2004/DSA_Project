#include <iostream>
#include "airline.h"

using namespace std;

void searchFlightByCity(string city)
{
    bool found = false;
    Flight *temp = head;

    // Convert user input to lower case for comparison
    string searchKey = toLowerCase(city);

    cout << "\n >> Smart Search Results for '" << city << "':\n";

    while (temp != NULL)
    {
        // Convert flight data to lower case
        string srcLower = toLowerCase(temp->source);
        string destLower = toLowerCase(temp->destination);

        // Check if the search term exists inside source OR destination
        if (srcLower.find(searchKey) != string::npos || destLower.find(searchKey) != string::npos)
        {
            cout << "Found: Flight " << temp->flightID
                 << " (" << temp->source << " -> " << temp->destination << ")"
                 << " | Price: $" << temp->price
                 << " | Open Seats: " << (temp->capacity - temp->bookedCount) << endl;
            found = true;
        }
        temp = temp->next;
    }
    if (!found)
        cout << "No flights found related to this city.\n";
}


void searchFlightByRoute(string src, string dest)

{
    bool found = false;
    Flight *temp = head;
    string srcKey = toLowerCase(src);
    string destKey = toLowerCase(dest);

    cout << "\n >> Searching flights FROM '" << src << "' TO '" << dest << "':\n";

    while (temp != NULL)
    {
        string currentSrc = toLowerCase(temp->source);
        string currentDest = toLowerCase(temp->destination);

        // Check if source contains user input AND destination contains user input
        if (currentSrc.find(srcKey) != string::npos && currentDest.find(destKey) != string::npos)
        {
            // Now matches the format of searchFlightByCity exactly
            cout << "Found: Flight " << temp->flightID
                 << " (" << temp->source << " -> " << temp->destination << ")"
                 << " | Price: $" << temp->price
                 << " | Open Seats: " << (temp->capacity - temp->bookedCount) << endl;
            found = true;
        }
        temp = temp->next;
    }
    if (!found)
        cout << "No direct flights found for this specific route.\n";
}
