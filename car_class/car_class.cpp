#include <iostream>
#include "Car.h"
#include "Truck.h"
#include "Bus.h"
using namespace std;

int main() {
    Car car("Toyota", 180, 5, "Petrol");
    Truck truck("Volvo", 140, 2, 5000);
    Bus bus("Mercedes", 120, 40, 23);

    car.displayInfo();
    cout << endl;

    truck.displayInfo();
    truck.loadCargo(200);
    truck.loadCargo("Bricks", 800);
    cout << endl;

    bus.displayInfo();

    return 0;
}
