#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

class SmartTrafficSystem {
private:
    int n;
    vector<vector<pair<int,int>>> graph;

public:
    SmartTrafficSystem(int nodes) {
        n = nodes;
        graph.resize(n);
    }

    void addRoad(int u, int v, int weight) {
        graph[u].push_back(make_pair(v, weight));
        graph[v].push_back(make_pair(u, weight));
    }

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
             << " to weight " << newWeight << "\n\n";
    }

    vector<int> dijkstra(int src) {

        vector<int> dist(n, INF);

        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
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

    void showShortestPaths(int source) {

        vector<int> dist = dijkstra(source);

        cout << "Shortest travel times from "
             << source << ":\n";

        for(int i = 0; i < n; i++) {
            cout << "To Intersection "
                 << i << " -> "
                 << dist[i] << "\n";
        }

        cout << "\n";
    }
};

int main() {

    SmartTrafficSystem traffic(4);

    traffic.addRoad(0,1,5);
    traffic.addRoad(0,2,2);
    traffic.addRoad(1,3,3);
    traffic.addRoad(2,3,4);

    cout << "=== Initial Traffic ===\n";
    traffic.showShortestPaths(0);

    cout << "=== Heavy Traffic Occurred ===\n";
    traffic.updateTraffic(0,2,10);

    traffic.showShortestPaths(0);

    return 0;
}
