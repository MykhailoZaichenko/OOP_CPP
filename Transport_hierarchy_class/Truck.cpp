#include "Truck.h"
#include <iostream>
using namespace std;

Truck::Truck(string b, int s, int c, double w)
    : Transport(b, s, c), cargoWeight(w) {}

void Truck::loadCargo(double w) {
    cargoWeight += w;
    cout << "Loaded " << w << " kg of cargo. Total: " << cargoWeight << " kg." << endl;
}

void Truck::loadCargo(string cargoName, double w) {
    cargoWeight += w;
    cout << "Loaded " << w << " kg of " << cargoName << ". Total: " << cargoWeight << " kg." << endl;
}

void Truck::displayInfo() const {
    cout << "Truck -> ";
    Transport::displayInfo();
    cout << "Cargo Weight: " << cargoWeight << " kg" << endl;
}
