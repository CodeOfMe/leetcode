// 1094. Car Pooling
#include "common.h"
class Solution {
public:
    // 事件 (time, passenger_change)。Python 用最小堆按 (time, change) 弹出；
    // 这里把所有事件按 (time, change) 升序排序，等价于堆的弹出顺序。
    bool carPooling(vector<vector<int>>& trips, int capacity) {
        vector<pair<int,int>> events; // (time, change)
        // 遍历每个行程，按上下车时间加入事件
        for (auto& t : trips) {
            int a = t[0], b = t[1], c = t[2];
            events.push_back({b, a});   // 上车站点
            events.push_back({c, -a});  // 下车站点（负数表示下车乘客）
        }
        sort(events.begin(), events.end());

        int cur = 0; // 当前载客量
        // 遍历事件，处理每个事件
        for (auto& e : events) {
            cur += e.second;
            if (cur > capacity) return false; // 超过容量限制
        }
        return true; // 全程未超出载客量
    }
};
