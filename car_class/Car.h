#pragma once
#ifndef TRANSPORT_H
#define TRANSPORT_H
#include <string>
using namespace std;

class Transport {
private:
    string brand;
    int maxSpeed;
    int capacity;

public:
    Transport(string b, int s, int c);
    string getBrand() const;
    void setBrand(string b);
    int getMaxSpeed() const;
    void setMaxSpeed(int s);
    int getCapacity() const;
    void setCapacity(int c);

    virtual void displayInfo() const;
    virtual ~Transport() {}
};

#endif
