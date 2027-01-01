// Ride Dispatch System - DSA Lab Final Project, BS(AI)-3D
// Module : Drivers: hash table and min heap
// Member : Faraz Hussain (25108301)
// Branch : feature/drivers
#pragma once
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Driver {
    int id;
    string name;
    int location;
    bool available;
    int trips;
    double earnings;
    Driver* next;       // next driver in the same bucket
};

class DriverTable {
    static const int SIZE = 11;
    Driver* table[SIZE] = {nullptr};
    int index(int id) const { return id % SIZE; }
public:
    Driver* find(int id) const {
        if (id <= 0) return nullptr;
        for (Driver* d = table[index(id)]; d; d = d->next)
            if (d->id == id) return d;
        return nullptr;
    }
    bool add(int id, const string& name, int location) {
        if (id <= 0 || find(id)) return false;
        int i = index(id);
        table[i] = new Driver{id, name, location, true, 0, 0.0, table[i]};
        return true;
    }
    vector<Driver*> all() const {
        vector<Driver*> list;
        for (int i = 0; i < SIZE; i++)
            for (Driver* d = table[i]; d; d = d->next) list.push_back(d);
        return list;
    }
    ~DriverTable() {
        for (Driver* d : all()) delete d;
    }
};

struct Candidate {
    int distance;
    Driver* driver;
};

class MinHeap {
    vector<Candidate> h;
    bool smaller(int a, int b) const {
        if (h[a].distance != h[b].distance) return h[a].distance < h[b].distance;
        return h[a].driver->id < h[b].driver->id;
    }
public:
    bool empty() const { return h.empty(); }
    void push(Candidate c) {
        h.push_back(c);
        for (int i = h.size() - 1; i > 0 && smaller(i, (i - 1) / 2); i = (i - 1) / 2)
            swap(h[i], h[(i - 1) / 2]);
    }
    Candidate pop() {
        Candidate top = h[0];
        h[0] = h.back();
        h.pop_back();
        int i = 0, n = h.size();
        while (true) {
            int best = i, l = 2 * i + 1, r = l + 1;
            if (l < n && smaller(l, best)) best = l;
            if (r < n && smaller(r, best)) best = r;
            if (best == i) break;
            swap(h[i], h[best]);
            i = best;
        }
        return top;
    }
};
