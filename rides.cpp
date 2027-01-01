// Ride Dispatch System - DSA Lab Final Project, BS(AI)-3D
// Module : Fare classes and ride queue
// Member : Hashir Gul (25108305)
// Branch : feature/queue
#pragma once
#include <string>
using namespace std;

class Fare {                         // abstract base class
public:
    virtual double calculate(int km) const = 0;
    virtual string type() const = 0;
    virtual ~Fare() {}
};
class EconomyFare : public Fare {
public:
    double calculate(int km) const override { return 100 + 40.0 * km; }
    string type() const override { return "Economy"; }
};
class PremiumFare : public Fare {
public:
    double calculate(int km) const override { return 200 + 65.0 * km; }
    string type() const override { return "Premium"; }
};

struct Ride {
    int id;
    string rider;
    int pickup, drop, km;
    double fare;
    string type;
    int driverId;                    // 0 = no driver yet
};

class RideQueue {                    // circular queue (first come, first served)
    static const int CAP = 20;
    Ride data[CAP];
    int front = 0, count = 0;
public:
    bool empty() const { return count == 0; }
    bool full() const { return count == CAP; }
    int size() const { return count; }
    bool enqueue(const Ride& r) {
        if (full()) return false;
        data[(front + count) % CAP] = r;
        count++;
        return true;
    }
    Ride dequeue() {
        Ride r = data[front];
        front = (front + 1) % CAP;
        count--;
        return r;
    }
    Ride at(int i) const { return data[(front + i) % CAP]; }
};
