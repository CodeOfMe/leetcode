// 787. Cheapest Flights Within K Stops
#include "common.h"
#include <tuple>
class Solution {
public:
    // Dijkstra 风格优先队列搜索，返回不超过 K 次中转的最便宜票价，否则 -1
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int K) {
        unordered_map<int, vector<pair<int, int>>> flight;   // 出发地 -> [(目的地, 价格)]
        for (auto& f : flights) flight[f[0]].push_back({f[1], f[2]});

        // 优先队列存 (价格, 城市, 剩余中转次数)，greater 使其成为最小堆
        using Item = tuple<int, int, int>;
        priority_queue<Item, vector<Item>, greater<Item>> heap;
        heap.push({0, src, K + 1});                 // 起点价格 0，K+1 次中转机会

        while (!heap.empty()) {
            auto [price, city, stop] = heap.top(); heap.pop();
            if (city == dst) return price;          // 到达目的地即返回
            else if (stop > 0) {
                for (auto& [c, p] : flight[city])
                    heap.push({price + p, c, stop - 1});
            }
        }
        return -1;
    }
};
