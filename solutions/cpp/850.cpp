// 850. Rectangle Area II
#include "common.h"
#include <array>

class Solution {
public:
    // 扫描线：按 y 处理矩形上下边界事件，count 维护每个 x 区间的覆盖次数
    int rectangleArea(vector<vector<int>>& rectangles) {
        // 收集所有 x 边界点，外加 0，排序去重
        vector<long long> xs;
        xs.push_back(0);
        for (auto& r : rectangles) { xs.push_back(r[0]); xs.push_back(r[2]); }
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());

        auto xidx = [&](long long v) {
            return (int)(lower_bound(xs.begin(), xs.end(), v) - xs.begin());
        };

        vector<int> count(xs.size(), 0);

        // 事件 {y, x1, x2, sig}
        vector<array<long long, 4>> L;
        for (auto& r : rectangles) {
            L.push_back({r[1], r[0], r[2], 1});
            L.push_back({r[3], r[0], r[2], -1});
        }
        sort(L.begin(), L.end());

        const long long MOD = 1000000007LL;
        long long cur_y = 0, cur_x_sum = 0, area = 0;
        for (auto& ev : L) {
            long long y = ev[0], x1 = ev[1], x2 = ev[2];
            int sig = (int)ev[3];
            area = (area + (y - cur_y) % MOD * (cur_x_sum % MOD)) % MOD;
            cur_y = y;

            int i1 = xidx(x1), i2 = xidx(x2);
            for (int i = i1; i < i2; i++) count[i] += sig;

            // 重新统计被覆盖的 x 总长度
            cur_x_sum = 0;
            for (int i = 0; i + 1 < (int)xs.size(); i++)
                if (count[i]) cur_x_sum += xs[i + 1] - xs[i];
        }
        return (int)area;
    }
};
