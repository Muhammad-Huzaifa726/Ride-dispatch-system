// Ride Dispatch System - DSA Lab Final Project, BS(AI)-3D
// Module : Menu, dispatch control, integration
// Member : Muhammad Huzaifa (25108306)
// Branch : feature/menu
#include <iostream>
#include <limits>
#include <cstdlib>
#include "graph.cpp"
#include "drivers.cpp"
#include "rides.cpp"
#include "history.cpp"
using namespace std;

class DispatchSystem {
    CityMap city;
    DriverTable drivers;
    RideQueue waiting;
    RideHistory history;
    vector<Ride> active;
    EconomyFare economy;
    PremiumFare premium;
    int nextRide = 101;

    static int readInt(const string& prompt) {
        int x;
        while (true) {
            cout << prompt;
            if (cin >> x) return x;
            if (cin.eof()) exit(0);
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Please enter a number.\n";
        }
    }
    static string readText(const string& prompt) {
        string s;
        cout << prompt;
        if (!getline(cin >> ws, s)) exit(0);
        return s;
    }
    int readPlace(const string& prompt) {
        int p = readInt(prompt);
        while (!city.valid(p)) p = readInt("  Invalid place. Try again: ");
        return p;
    }
    // Give the ride to the nearest free driver; false if none is free
    bool assign(Ride r) {
        vector<int> parent;
        vector<int> dist = city.dijkstra(r.pickup, parent);
        MinHeap heap;
        for (Driver* d : drivers.all())
            if (d->available && dist[d->location] < INF)
                heap.push({dist[d->location], d});
        if (heap.empty()) return false;
        Candidate best = heap.pop();
        best.driver->available = false;
        r.driverId = best.driver->id;
        active.push_back(r);
        cout << "  Ride " << r.id << " assigned to " << best.driver->name
             << " (" << best.distance << " km away)\n";
        return true;
    }
    void dispatchWaiting() {
        while (!waiting.empty()) {
            if (!assign(waiting.at(0))) return;
            waiting.dequeue();
        }
    }
    void requestRide() {
        if (waiting.full()) { cout << "  Queue is full. Try later.\n"; return; }
        string rider = readText("Rider name: ");
        int from = readPlace("Pickup place number: ");
        int to = readPlace("Drop place number: ");
        if (from == to) { cout << "  Pickup and drop cannot be the same.\n"; return; }
        int choice = readInt("1. Economy  2. Premium: ");
        const Fare& fare = choice == 2 ? static_cast<const Fare&>(premium) : economy;
        vector<int> parent;
        int km = city.dijkstra(from, parent)[to];
        if (km >= INF) { cout << "  No road between these places.\n"; return; }
        Ride r{nextRide++, rider, from, to, km, fare.calculate(km), fare.type(), 0};
        cout << "  Route: " << city.route(from, to) << "\n";
        cout << "  Distance: " << km << " km   Fare: Rs " << r.fare << "\n";
        if (!assign(r)) {
            waiting.enqueue(r);
            cout << "  No driver free. Ride " << r.id << " added to queue (position "
                 << waiting.size() << ")\n";
        }
    }
    void completeRide() {
        int id = readInt("Ride id to complete: ");
        for (size_t i = 0; i < active.size(); i++) {
            if (active[i].id != id) continue;
            Ride r = active[i];
            Driver* d = drivers.find(r.driverId);
            d->available = true;
            d->location = r.drop;
            d->trips++;
            d->earnings += r.fare;
            history.add(r);
            active.erase(active.begin() + i);
            cout << "  Ride " << id << " completed. " << d->name << " is now at "
                 << city.name(r.drop) << "\n";
            dispatchWaiting();
            return;
        }
        cout << "  No active ride with this id.\n";
    }
    void addDriver() {
        int id = readInt("Driver id (positive): ");
        string name = readText("Driver name: ");
        int at = readPlace("Current place number: ");
        if (drivers.add(id, name, at)) {
            cout << "  Driver added.\n";
            dispatchWaiting();
        } else cout << "  Id is invalid or already used.\n";
    }
    void showDrivers() {
        for (Driver* d : drivers.all())
            cout << "  " << d->id << " | " << d->name << " | " << city.name(d->location)
                 << " | " << (d->available ? "Free" : "Busy") << " | trips " << d->trips
                 << " | Rs " << d->earnings << "\n";
    }
    void showPending() {
        cout << "Active rides:\n";
        for (const Ride& r : active)
            cout << "  Ride " << r.id << " | " << r.rider << " | driver " << r.driverId << "\n";
        cout << "Waiting queue:\n";
        for (int i = 0; i < waiting.size(); i++)
            cout << "  Ride " << waiting.at(i).id << " | " << waiting.at(i).rider << "\n";
    }
    void searchRide() {
        const Ride* r = history.search(readInt("Ride id: "));
        if (!r) { cout << "  Not found in completed rides.\n"; return; }
        cout << "  " << r->rider << ": " << city.name(r->pickup) << " to "
             << city.name(r->drop) << ", Rs " << r->fare << "\n";
    }
public:
    DispatchSystem() {
        for (const char* p : {"Saddar", "Blue Area", "F-10", "G-11", "H-8", "I-8"})
            city.addPlace(p);
        city.addRoad(0, 4, 9);  city.addRoad(0, 5, 8);  city.addRoad(5, 4, 3);
        city.addRoad(4, 1, 6);  city.addRoad(4, 3, 7);  city.addRoad(1, 2, 6);
        city.addRoad(2, 3, 4);
        drivers.add(1, "Ali", 1);
        drivers.add(2, "Sara", 3);
    }
    void run() {
        while (true) {
            cout << "\n===== RIDE DISPATCH SYSTEM =====\n"
                 << "1. Request ride      2. Complete ride\n"
                 << "3. Add driver        4. Show drivers\n"
                 << "5. Active / waiting  6. Ride history\n"
                 << "7. Search ride       8. City map\n"
                 << "9. Nearby places     0. Exit\n";
            switch (readInt("Choose: ")) {
                case 1: city.show(); requestRide(); break;
                case 2: completeRide(); break;
                case 3: city.show(); addDriver(); break;
                case 4: showDrivers(); break;
                case 5: showPending(); break;
                case 6: history.report(); break;
                case 7: searchRide(); break;
                case 8: city.show(); break;
                case 9: city.nearby(readPlace("Place number: "), 2); break;
                case 0: return;
                default: cout << "  Invalid choice.\n";
            }
        }
    }
};

int main() {
    DispatchSystem app;
    app.run();
}
