#include <iostream>
#include "Car.h"
#include "Truck.h"
#include "Bus.h"
using namespace std;

int main() {
    Car car("Toyota", 180, 5, "Petrol");
    Truck truck("Volvo", 140, 2, 5000);
    Bus bus("Mercedes", 120, 40, 23);

    cout << "Demo of dynamic polymorphism" << endl;

    Transport* vehicles[] = { &car, &truck, &bus };

    for (int i = 0; i < 3; i++) {
        vehicles[i]->displayInfo();
        cout << endl;
    }

    Truck* truckPtr = dynamic_cast<Truck*>(vehicles[1]);
    if (truckPtr) {
        truckPtr->loadCargo(200);
        truckPtr->loadCargo("Bricks", 800);
    }

    cout << "Demo of static polymorphism" << endl;
    truck.loadCargo(200);
    truck.loadCargo("Bricks", 800);
    cout << endl;

    return 0;
}
