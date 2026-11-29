// 743. Network Delay Time
#include "common.h"
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int N, int K) {
        // 邻接表 + 优先队列（小顶堆）实现 Dijkstra，还原 Python 的 heapq 解法
        unordered_map<int, vector<pair<int,int>>> adj;
        for (auto &e : times) adj[e[0]].push_back({e[1], e[2]});

        // 用 greater 让 priority_queue 变成小顶堆
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> q;
        q.push({0, K});
        unordered_map<int,int> t; // 已确定最短时间的节点

        while (!q.empty()) {
            auto [time, node] = q.top(); q.pop();
            if (t.count(node)) continue;
            t[node] = time; // 记录当前节点最短时间
            for (auto &[v, w] : adj[node])
                q.push({time + w, v}); // 更新邻接节点入队
        }
        // 所有节点都可达时返回最长时间，否则 -1
        if ((int)t.size() != N) return -1;
        int ans = 0;
        for (auto &kv : t) ans = max(ans, kv.second);
        return ans;
    }
};
