#pragma once
#include "Transport.h"

class Car : public Transport {
private:
    string fuelType;

public:
    Car(string b, int s, int c, string f);
    void displayInfo() const override;
};
