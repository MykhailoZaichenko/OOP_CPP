#include "Bus.h"
#include <iostream>
using namespace std;

Bus::Bus(string b, int s, int c, int r)
    : Transport(b, s, c), routeNumber(r) {}

void Bus::displayInfo() const {
    cout << "Bus -> ";
    Transport::displayInfo();
    cout << "Route Number: " << routeNumber << endl;
}
