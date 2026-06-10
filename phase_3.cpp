#include <bits/stdc++.h>
using namespace std;

/*
 Phase 3: Predictive Traffic Optimization
 -----------------------------------------
 - Dynamic arrivals
 - Fair scheduling
 - Moving average prediction
*/

struct Road {
    string name;
    int vehicles;
    int waitingTime;
    queue<int> lastArrivals;
};

int getPrediction(queue<int> q) {
    if (q.empty()) return 0;

    int sum = 0;
    int size = q.size();

    while (!q.empty()) {
        sum += q.front();
        q.pop();
    }

    return sum / size;  // moving average
}

int main() {

    srand(time(0));

    vector<Road> roads = {
        {"North", 20, 0},
        {"South", 15, 0},
        {"East", 10, 0},
        {"West", 5, 0}
    };

    int cycles = 20;
    int clearRate = 6;

    cout << "Smart Traffic Simulation - Phase 3 (Predictive)\n";
    cout << "------------------------------------------------\n\n";

    for (int time = 1; time <= cycles; time++) {

        cout << "Cycle " << time << endl;

        // 🔹 Step 1: Vehicles arrive
        for (int i = 0; i < roads.size(); i++) {

            int arriving = rand() % 6;
            roads[i].vehicles += arriving;

            // store arrival history (max 3 values)
            roads[i].lastArrivals.push(arriving);
            if (roads[i].lastArrivals.size() > 3)
                roads[i].lastArrivals.pop();
        }

        // 🔹 Step 2: Build priority queue with prediction
        priority_queue<pair<int,int>> pq;

        for (int i = 0; i < roads.size(); i++) {

            int predicted = getPrediction(roads[i].lastArrivals);

            int priority =
                roads[i].vehicles +
                roads[i].waitingTime +
                predicted;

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

        // 🔹 Step 5: Update waiting times
        for (int i = 0; i < roads.size(); i++) {
            if (i != greenIndex)
                roads[i].waitingTime++;
        }

        // 🔹 Step 6: Print state
        for (int i = 0; i < roads.size(); i++) {
            int predicted = getPrediction(roads[i].lastArrivals);

            cout << "  " << roads[i].name
                 << " | Vehicles: " << roads[i].vehicles
                 << " | Waiting: " << roads[i].waitingTime
                 << " | Predicted: " << predicted
                 << endl;
        }

        cout << "---------------------------------\n";
    }

    cout << "\nSimulation Completed.\n";
    return 0;
}
