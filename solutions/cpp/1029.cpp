// 1029. Two City Scheduling
#include "common.h"

class Solution {
public:
    // 按 |A-B| 升序稳定排序，再从差值最大的人开始贪心分配：
    // 去 A 更便宜且 A 未满，或 B 已满，则去 A。
    int twoCitySchedCost(vector<vector<int>>& costs) {
        stable_sort(costs.begin(), costs.end(), [](const vector<int>& x, const vector<int>& y) {
            return abs(x[0] - x[1]) < abs(y[0] - y[1]);
        });
        int n = (int)costs.size(), N = n / 2;
        int a = 0, b = 0, total = 0;
        for (int i = n - 1; i >= 0; i--) {          // 反向遍历：优先处理差值大的
            int c1 = costs[i][0], c2 = costs[i][1];
            if ((c1 <= c2 && a < N) || b >= N) {
                total += c1; a += 1;
            } else {
                total += c2; b += 1;
            }
        }
        return total;
    }
};
