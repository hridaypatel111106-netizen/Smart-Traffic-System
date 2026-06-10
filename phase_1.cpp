#include <bits/stdc++.h>
using namespace std;

struct road {
    string name;
    int vehicles;
    int waitingtime;
};

int main() {
    vector<road> roads = {
        {"North" , 30 , 0},
        {"South" , 10 , 0},
        {"East" , 20 , 0},
        {"West" , 5 , 0}
    };


    for(int cycle = 1; cycle <=5; cycle++) {
           priority_queue<pair<int, int>> pq;
        for(int i=0; i<roads.size(); i++) {
         
           int priority = roads[i].vehicles + roads[i].waitingtime;
           pq.push({priority , i});
    }
        int greenindex = pq.top().second;
        pq.pop();
        cout << "Cycle " << cycle << " Green: " 
         << roads[greenindex].name << endl;
        roads[greenindex].vehicles =
        max(0, roads[greenindex].vehicles - 5);
        roads[greenindex].waitingtime = 0;

    for(int i = 0; i < roads.size(); i++) {
        if(i != greenindex)
            roads[i].waitingtime++;
    }

    }
    
    priority_queue<pair<int, int>> pq;
    auto top = pq.top();
    pq.pop();

    road greenRoad = roads[top.second];

    cout << "Green Signal: " << greenRoad.name
         << " with " << greenRoad.vehicles << " vehicles\n";

    return 0;    
}

