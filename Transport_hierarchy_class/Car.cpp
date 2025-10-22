#include "Car.h"
#include <iostream>
using namespace std;

Car::Car(string b, int s, int c, string f)
    : Transport(b, s, c), fuelType(f) {}

void Car::displayInfo() const {
    cout << "Car -> ";
    Transport::displayInfo();
    cout << "Fuel Type: " << fuelType << endl;
}
