// Ride Dispatch System - DSA Lab Final Project, BS(AI)-3D
// Module : City map: graph, Dijkstra, BFS
// Member : Hashir Gul (25108305)
// Branch : feature/graph
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

const int INF = 1000000;

class CityMap {
    vector<string> names;
    vector<vector<pair<int, int>>> adj;   // {neighbour, distance in km}
public:
    int addPlace(const string& n) {
        names.push_back(n);
        adj.push_back({});
        return names.size() - 1;
    }
    void addRoad(int a, int b, int km) {
        adj[a].push_back({b, km});
        adj[b].push_back({a, km});
    }
    int size() const { return names.size(); }
    bool valid(int p) const { return p >= 0 && p < size(); }
    string name(int p) const { return names[p]; }

    // Dijkstra: distance from src to every place; parent[] rebuilds the path
    vector<int> dijkstra(int src, vector<int>& parent) const {
        vector<int> dist(size(), INF);
        parent.assign(size(), -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        dist[src] = 0;
        pq.push({0, src});
        while (!pq.empty()) {
            int d = pq.top().first, u = pq.top().second;
            pq.pop();
            if (d > dist[u]) continue;          // outdated entry
            for (auto& e : adj[u]) {
                if (d + e.second < dist[e.first]) {
                    dist[e.first] = d + e.second;
                    parent[e.first] = u;
                    pq.push({dist[e.first], e.first});
                }
            }
        }
        return dist;
    }
    string route(int src, int dest) const {
        vector<int> parent;
        dijkstra(src, parent);
        string path = names[dest];
        for (int p = parent[dest]; p != -1; p = parent[p])
            path = names[p] + " -> " + path;
        return path;
    }
    // BFS: places that can be reached within the given number of roads
    void nearby(int src, int maxStops) const {
        vector<int> level(size(), -1);
        queue<int> q;
        level[src] = 0;
        q.push(src);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (u != src) cout << "  " << names[u] << " (" << level[u] << " stop)\n";
            if (level[u] == maxStops) continue;
            for (auto& e : adj[u])
                if (level[e.first] == -1) {
                    level[e.first] = level[u] + 1;
                    q.push(e.first);
                }
        }
    }
    void show() const {
        for (int i = 0; i < size(); i++) {
            cout << "  " << i << ". " << names[i] << " :";
            for (auto& e : adj[i]) cout << " " << names[e.first] << "(" << e.second << "km)";
            cout << "\n";
        }
    }
};
