#pragma once
#include "Transport.h"

class Truck : public Transport {
private:
    double cargoWeight;

public:
    Truck(string b, int s, int c, double w);
    void loadCargo(double w);
    void loadCargo(string cargoName, double w);
    void displayInfo() const override;
};
