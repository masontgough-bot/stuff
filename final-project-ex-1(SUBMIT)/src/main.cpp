#include <iostream>
#include "Graph.h"
#include <vector>
#include <fstream>
#include <unordered_map>

using namespace std;


int main(){

    Graph g;
    unordered_map<string, Vertex*> airportMap;

    ifstream airportFile ("airports.txt");
    string name;

    if (!airportFile) {
    cerr << "Error opening airports.txt\n";
    return 1;
}

while (airportFile >> name) {
    Vertex* v = new Vertex(name);
    g.addVertex(v);
    airportMap[name] = v;
}
airportFile.close();

// -------------------------------
// Load Flights from file
// -------------------------------
ifstream flightFile("flights.txt");
string from, to;
int distance;
int cost;

if (!flightFile) {
    cerr << "Error opening flights.txt\n";
    return 1;
}

while (flightFile >> from >> to >> distance >> cost) {
    g.addEdge(airportMap[from], airportMap[to], distance, cost);
}
flightFile.close();


    while (true) {


        cout << "\n===== AIR TRAVEL PLANNER =====\n";
        cout << "1. Plan a Flight\n";
        cout << "2. Exit\n";
        cout << "Choose option: ";


        int menuChoice;
        cin >> menuChoice;


        if (menuChoice == 2) {
            cout << "Goodbye!\n";
            break;
        }


        // -----------------------------------
        // Show airport list
        // -----------------------------------
        cout << "\nAvailable Airports:\n";
        for (int i = 0; i < g.vertices.size(); i++) {
            cout << i << ". " << g.vertices[i]->data << "\n";
        }


        // -----------------------------------
        // Choose start
        // -----------------------------------
        cout << "\nChoose starting airport (index): ";
        int startIndex;
        cin >> startIndex;


        // -----------------------------------
        // Choose destination
        // -----------------------------------
        cout << "Choose destination airport (index): ";
        int destIndex;
        cin >> destIndex;


        Vertex *start = g.vertices[startIndex];
        Vertex *destination = g.vertices[destIndex];


        // -----------------------------------
        // Pick preference
        // -----------------------------------
        cout << "\nChoose preference:\n";
        cout << "1. Cheapest Price\n";
        cout << "2. Shortest Distance\n";
        cout << "3. Least Number of Stops\n";
        cout << "Enter option: ";


        int pref;
        cin >> pref;


        Waypoint *result = nullptr;


        // -----------------------------------
        // Run search based on preference
        // -----------------------------------
        if (pref == 1) {
            cout << "\nFinding cheapest route...\n";
            result = g.ucs(start, destination, true); // use cost
        } else if (pref == 2) {
            cout << "\nFinding shortest distance...\n";
            result = g.ucs(start, destination,
                           false); // will use distance later once fixed
        } else {
            cout << "\nFinding least number of stops...\n";
            result = g.bfs(start, destination);
        }


        // -----------------------------------
        // Print route
        // -----------------------------------
        if (!result) {
            cout << "\nNo route found.\n\n";
            continue;
        }


        vector<string> path;
        Waypoint *temp = result;


        while (temp != nullptr) {
            path.push_back(temp->vertex->data);
            temp = temp->parent;
        }


        cout << "\nYour route: ";
        for (int i = path.size() - 1; i >= 0; i--) {
            cout << path[i];
            if (i > 0)
                cout << " -> ";
        }


        cout << "\nTotal Distance: " << result->totalDistance << " miles";
        cout << "\nTotal Cost: $" << result->totalCost;
        cout << "\nStops: " << (int)path.size() - 1 << "\n\n";
    }


    return 0;
}