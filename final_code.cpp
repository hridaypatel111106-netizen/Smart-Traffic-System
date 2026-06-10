#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

// ================= TRAFFIC SIGNAL =================
class TrafficSignal {
private:
    string currentLight;

public:
    TrafficSignal() {
        currentLight = "RED";
    }

    void changeLight(string light) {
        currentLight = light;
    }

    string getLight() {
        return currentLight;
    }
};

// ================= SMART TRAFFIC SYSTEM =================
class SmartTrafficSystem {
private:
    int n;
    vector<vector<pair<int,int> > > graph;
    vector<TrafficSignal> signals;

public:
    SmartTrafficSystem(int nodes) {
        n = nodes;
        graph.resize(n);
        signals.resize(n);
    }

    // Add road
    void addRoad(int u, int v, int weight) {
        graph[u].push_back(make_pair(v, weight));
        graph[v].push_back(make_pair(u, weight));
    }

    // Update traffic dynamically
    void updateTraffic(int u, int v, int newWeight) {

        for(int i = 0; i < graph[u].size(); i++) {
            if(graph[u][i].first == v) {
                graph[u][i].second = newWeight;
            }
        }

        for(int i = 0; i < graph[v].size(); i++) {
            if(graph[v][i].first == u) {
                graph[v][i].second = newWeight;
            }
        }

        cout << "Traffic updated between "
             << u << " and " << v
             << " to " << newWeight << endl;
    }

    // Dijkstra Algorithm
    vector<int> dijkstra(int src) {

        vector<int> dist(n, INF);

        priority_queue<
            pair<int,int>,
            vector<pair<int,int> >,
            greater<pair<int,int> >
        > pq;

        dist[src] = 0;
        pq.push(make_pair(0, src));

        while(!pq.empty()) {

            pair<int,int> top = pq.top();
            pq.pop();

            int currDist = top.first;
            int u = top.second;

            if(currDist > dist[u]) continue;

            for(int i = 0; i < graph[u].size(); i++) {

                int v = graph[u][i].first;
                int weight = graph[u][i].second;

                if(dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    pq.push(make_pair(dist[v], v));
                }
            }
        }

        return dist;
    }

    // Show shortest paths
    void showShortestPaths(int source) {

        vector<int> dist = dijkstra(source);

        cout << "\nShortest travel times from "
             << source << ":\n";

        for(int i = 0; i < n; i++) {
            cout << "To Intersection "
                 << i << " -> "
                 << dist[i] << endl;
        }
    }

    // Intelligent signal handling
    void manageSignal(int intersection, int vehicleCount) {

        if(vehicleCount > 20) {
            signals[intersection].changeLight("GREEN");
        } else {
            signals[intersection].changeLight("RED");
        }

        cout << "Intersection "
             << intersection
             << " Light: "
             << signals[intersection].getLight()
             << endl;
    }

    // Emergency mode
    void emergencyMode(int src, int dest) {

        cout << "\nEmergency Mode Activated!\n";

        vector<int> dist = dijkstra(src);

        cout << "Fastest route to "
             << dest
             << " takes time: "
             << dist[dest] << endl;

        for(int i = 0; i < n; i++)
            signals[i].changeLight("RED");

        signals[src].changeLight("GREEN");

        cout << "Source signal turned GREEN for emergency.\n";
    }
};

// ================= MAIN =================
int main() {

    int nodes = 5;
    SmartTrafficSystem system(nodes);

    // Initial roads
    system.addRoad(0,1,5);
    system.addRoad(0,2,2);
    system.addRoad(1,3,3);
    system.addRoad(2,3,4);
    system.addRoad(3,4,6);

    int choice;

    while(true) {

        cout << "\n===== SMART TRAFFIC SYSTEM =====\n";
        cout << "1. Show Shortest Paths\n";
        cout << "2. Update Traffic\n";
        cout << "3. Manage Signal\n";
        cout << "4. Emergency Mode\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

        if(choice == 1) {
            int src;
            cout << "Enter source intersection: ";
            cin >> src;
            system.showShortestPaths(src);
        }
        else if(choice == 2) {
            int u,v,w;
            cout << "Enter u v newWeight: ";
            cin >> u >> v >> w;
            system.updateTraffic(u,v,w);
        }
        else if(choice == 3) {
            int intersection, vehicles;
            cout << "Enter intersection and vehicle count: ";
            cin >> intersection >> vehicles;
            system.manageSignal(intersection, vehicles);
        }
        else if(choice == 4) {
            int src,dest;
            cout << "Enter emergency source and destination: ";
            cin >> src >> dest;
            system.emergencyMode(src,dest);
        }
        else if(choice == 5) {
            break;
        }
        else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
