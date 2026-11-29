// 815. Bus Routes
#include "common.h"
class Solution {
public:
    // BFS 按“乘车次数”分层：travel 是当前层可达的站点集合，
    // 每扩展一层 travelTaken 加一；path 是站点 -> 线路索引 的邻接表。
    int numBusesToDestination(vector<vector<int>>& routes, int source, int target) {
        if (source == target) return 0;
        unordered_map<int, vector<int>> path;
        for (int i = 0; i < (int)routes.size(); i++)
            for (int bus : routes[i]) path[bus].push_back(i);

        unordered_set<int> used;
        vector<int> travel = {source};
        int travelTaken = 0;
        while (!travel.empty()) {
            vector<int> newTravel;
            for (int bus : travel) {
                if (bus == target) return travelTaken;
                for (int route : path[bus]) {
                    if (used.count(route)) continue;
                    used.insert(route);
                    for (int nextBus : routes[route])
                        if (nextBus != bus) newTravel.push_back(nextBus);
                }
            }
            travelTaken += 1;
            travel = move(newTravel);
        }
        return -1;
    }
};
