#pragma once
#include <iostream>
#include <fstream>
#include <stdexcept>

using namespace std;

class Rational {
private:
    int numerator;
    int denominator;

    int gcd(int a, int b) const;
    void reduce();

public:
    Rational();
    Rational(int num, int den);
    Rational(const Rational& other);

    Rational& operator=(const Rational& other);
    int operator[](int index) const;
    Rational operator+(const Rational& other) const;
    Rational operator-(const Rational& other) const;
    Rational operator*(const Rational& other) const;
    Rational operator/(const Rational& other) const;

    explicit operator double() const;
    explicit operator int() const;

    friend istream& operator>>(istream& in, Rational& r);
    friend ostream& operator<<(ostream& out, const Rational& r);

    void saveToFile(const char* filename) const;
    void loadFromFile(const char* filename);

    void printDecimal() const;
};

Rational inputRational(const string& prompt);
bool checkHaveR1(bool haveR1);
void showMenu();
