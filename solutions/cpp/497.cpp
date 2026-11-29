// 497. Random Point in Non-overlapping Rectangles
#include "common.h"
class Solution {
    // ranges 为各矩形面积前缀和；pick 时随机取 t 定位矩形，再在矩形内随机取点。
    vector<vector<int>> rects;
    vector<long long> ranges;
    long long sm = 0;
public:
    Solution(vector<vector<int>>& rects) : rects(rects) {
        for (auto& r : rects) {
            long long w = (long long)r[2] - r[0] + 1;
            long long h = (long long)r[3] - r[1] + 1;
            sm += w * h;
            ranges.push_back(sm);
        }
    }

    vector<int> pick() {
        long long t = (long long)(rand() % sm) + 1;  // [1, total]
        int idx = (int)(lower_bound(ranges.begin(), ranges.end(), t) - ranges.begin());
        auto& r = rects[idx];
        int x1 = r[0], y1 = r[1], x2 = r[2], y2 = r[3];
        int x = x1 + rand() % (x2 - x1 + 1);
        int y = y1 + rand() % (y2 - y1 + 1);
        return {x, y};
    }
};
