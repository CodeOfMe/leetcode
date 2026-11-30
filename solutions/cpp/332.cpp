// 332. Reconstruct Itinerary
#include "common.h"

class Solution {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        // 用最小堆维护每个起点的目的地集合，贪心取字典序最小
        unordered_map<string, priority_queue<string, vector<string>, greater<string>>> graph;
        for (auto& t : tickets) graph[t[0]].push(t[1]);

        vector<string> stack{"JFK"}, reached;
        while (!stack.empty()) {
            string& cur = stack.back();
            auto it = graph.find(cur);
            if (it != graph.end() && !it->second.empty()) {
                stack.push_back(it->second.top());
                it->second.pop();
            } else {
                reached.push_back(stack.back());
                stack.pop_back();
            }
        }
        reverse(reached.begin(), reached.end());
        return reached;
    }
};
