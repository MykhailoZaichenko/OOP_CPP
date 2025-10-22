#pragma once
#include "Transport.h"

class Bus : public Transport {
private:
    int routeNumber;

public:
    Bus(string b, int s, int c, int r);
    void displayInfo() const override;
};
