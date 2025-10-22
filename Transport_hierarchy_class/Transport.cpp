#include "Transport.h"
#include <iostream>
using namespace std;

Transport::Transport(string b, int s, int c)
    : brand(b), maxSpeed(s), capacity(c) {}

string Transport::getBrand() const { return brand; }
void Transport::setBrand(string b) { brand = b; }

int Transport::getMaxSpeed() const { return maxSpeed; }
void Transport::setMaxSpeed(int s) { maxSpeed = s; }

int Transport::getCapacity() const { return capacity; }
void Transport::setCapacity(int c) { capacity = c; }

void Transport::displayInfo() const {
    cout << "Brand: " << brand
        << ", Max Speed: " << maxSpeed
        << ", Capacity: " << capacity << endl;
}
