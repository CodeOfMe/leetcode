// 452. Minimum Number of Arrows to Burst Balloons
#include "common.h"
class Solution {
public:
    // 按区间结束位置排序，贪心：起点大于当前箭位置则加一支箭
    int findMinArrowShots(vector<vector<int>>& points) {
        sort(points.begin(), points.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });
        if (points.empty()) return 0;
        int res = 1;
        int curr = points[0][1];
        for (auto& p : points) {
            if (p[0] > curr) { res++; curr = p[1]; }
        }
        return res;
    }
};
