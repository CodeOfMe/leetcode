// 391. Perfect Rectangle
#include "common.h"

class Solution {
public:
    // 用哈希表统计每个角点出现次数（key = y 高位拼 x）。完全覆盖时，
    // 最终只应剩四个外角各出现一次，其余内点出现 2 或 4 次，且总面积等于大矩形面积。
    bool isRectangleCover(vector<vector<int>>& rectangles) {
        unordered_map<long long, int> cnt;
        auto key = [](int x, int y) -> long long {
            return ((long long)y << 32) | (x & 0xffffffffLL);
        };
        long long x1 = LLONG_MAX, y1 = LLONG_MAX, x2 = LLONG_MIN, y2 = LLONG_MIN, area = 0;
        for (auto& r : rectangles) {
            int a = r[0], b = r[1], c = r[2], d = r[3];
            cnt[key(a, b)]++;
            cnt[key(a, d)]++;
            cnt[key(c, d)]++;
            cnt[key(c, b)]++;
            x1 = min(x1, (long long)a); y1 = min(y1, (long long)b);
            x2 = max(x2, (long long)c); y2 = max(y2, (long long)d);
            area += (long long)(c - a) * (d - b);
        }
        long long corners[4] = {key(x1, y1), key(x1, y2), key(x2, y2), key(x2, y1)};
        for (long long k : corners) {
            if (cnt[k] != 1) return false;
            cnt.erase(k);
        }
        for (auto& p : cnt) {
            if (p.second != 2 && p.second != 4) return false;
        }
        return area == (x2 - x1) * (y2 - y1);
    }
};
