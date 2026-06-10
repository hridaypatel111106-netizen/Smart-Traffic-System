#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

// Dijkstra Algorithm
vector<int> dijkstra(int src, vector<vector<pair<int,int>>> &graph) {
    int n = graph.size();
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

int main() {

    int n = 4;
    vector<vector<pair<int,int>>> graph(n);

    // Add edges (u, v, weight)
    graph[0].push_back(make_pair(1,5));
    graph[1].push_back(make_pair(0,5));

    graph[0].push_back(make_pair(2,2));
    graph[2].push_back(make_pair(0,2));

    graph[1].push_back(make_pair(3,3));
    graph[3].push_back(make_pair(1,3));

    graph[2].push_back(make_pair(3,4));
    graph[3].push_back(make_pair(2,4));

    cout << "Multi-Intersection Traffic Network\n";
    cout << "----------------------------------\n";

    int source = 0;

    vector<int> distances = dijkstra(source, graph);

    cout << "Shortest travel times from Intersection "
         << source << ":\n";

    for(int i = 0; i < n; i++) {
        cout << "To Intersection " << i
             << " -> " << distances[i] << endl;
    }

    return 0;
}
