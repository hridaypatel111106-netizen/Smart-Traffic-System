#include <bits/stdc++.h>
using namespace std;

/*
 Phase 2: Traffic Simulation Engine
 -----------------------------------
 - Vehicles arrive randomly
 - Smart signal scheduling
 - Fairness using waiting time
*/

struct Road {
    string name;
    int vehicles;
    int waitingTime;
};

int main() {

    srand(time(0));  // Seed for randomness

    vector<Road> roads = {
        {"North", 20, 0},
        {"South", 15, 0},
        {"East", 10, 0},
        {"West", 5, 0}
    };

    int cycles = 15;
    int clearRate = 6;   // vehicles cleared per green signal

    cout << "Smart Traffic Simulation - Phase 2\n";
    cout << "-----------------------------------\n\n";

    for (int time = 1; time <= cycles; time++) {

        cout << "Cycle " << time << endl;

        // 🔹 Step 1: Vehicles arrive randomly
        for (int i = 0; i < roads.size(); i++) {
            int arriving = rand() % 6;   // 0 to 5 cars
            roads[i].vehicles += arriving;
        }

        // 🔹 Step 2: Build priority queue
        priority_queue<pair<int,int>> pq;

        for (int i = 0; i < roads.size(); i++) {
            int priority = roads[i].vehicles + roads[i].waitingTime;
            pq.push({priority, i});
        }

        // 🔹 Step 3: Choose green road
        int greenIndex = pq.top().second;
        pq.pop();

        cout << "GREEN: " << roads[greenIndex].name << endl;

        // 🔹 Step 4: Clear vehicles
        roads[greenIndex].vehicles =
            max(0, roads[greenIndex].vehicles - clearRate);

        roads[greenIndex].waitingTime = 0;

        // 🔹 Step 5: Increase waiting time for others
        for (int i = 0; i < roads.size(); i++) {
            if (i != greenIndex)
                roads[i].waitingTime++;
        }

        // 🔹 Step 6: Print status
        for (auto &r : roads) {
            cout << "  " << r.name
                 << " | Vehicles: " << r.vehicles
                 << " | Waiting: " << r.waitingTime
                 << endl;
        }

        cout << "---------------------------\n";
    }

    cout << "\nSimulation Completed.\n";

    return 0;
}
