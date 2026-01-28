#include <iostream>
#include <algorithm>
#include <cctype>
#include "airline.h"

using namespace std;

void pauseAndWait()
{
    cout << "\n(Press Enter to continue...)";
    cin.get();
}

string toLowerCase(string str)
{
    string lowerStr = str;
    transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(), ::tolower);
    return lowerStr;
}
