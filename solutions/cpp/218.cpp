// 218. The Skyline Problem
#include "common.h"
#include <array>
class Solution {
public:
    // 事件法：开始事件 (L,-H,R)，结束事件 (R,0,INF)。优先队列维护当前最高楼。
    vector<vector<int>> getSkyline(vector<vector<int>>& buildings) {
        vector<array<long long,3>> events;
        for (auto& b : buildings)
            events.push_back({b[0], -(long long)b[2], b[1]});
        for (auto& b : buildings)
            events.push_back({b[1], 0, (long long)INT_MAX});
        // Python tuple 排序：先 x 再 negH（0 视为 INF 排最后），与原始顺序一致
        sort(events.begin(), events.end(), [](auto& a, auto& b){
            if (a[0] != b[0]) return a[0] < b[0];
            if (a[1] != b[1]) return a[1] < b[1];
            return a[2] < b[2];
        });
        vector<vector<int>> res;
        // 小顶堆按 (negH, R)，堆顶是当前最高（negH 最小）
        using P = pair<long long,long long>;
        priority_queue<P, vector<P>, greater<P>> hp;
        hp.push({0, LLONG_MAX}); // 哨兵
        long long lastH = 0; // 对应 res[-1][1] 初值
        for (auto& e : events) {
            long long x = e[0], negH = e[1], R = e[2];
            while (x >= hp.top().second) hp.pop();
            if (negH) hp.push({negH, R});
            if (lastH + hp.top().first) {
                res.push_back({(int)x, (int)(-hp.top().first)});
                lastH = -hp.top().first;
            }
        }
        return res;
    }
};
