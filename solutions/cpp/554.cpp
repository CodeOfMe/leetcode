// 554. Brick Wall
#include "common.h"
class Solution {
public:
    // 统计每行砖块边界点（不含墙末尾）出现次数，穿过边界最多的竖线即最少穿砖数
    // 结果 = 墙高 m - 最大边界点数
    int leastBricks(vector<vector<int>>& wall) {
        unordered_map<int, int> cnt;
        int m = wall.size();
        int mx = 0;
        for (auto& row : wall) {
            int x = 0;
            // 每行去掉末尾边界（墙末尾不算内部边界点）
            for (int j = 0; j + 1 < (int)row.size(); j++) {
                x += row[j];
                mx = max(mx, ++cnt[x]);
            }
        }
        return m - mx;  // 总高度减去最大边界点数
    }
};
