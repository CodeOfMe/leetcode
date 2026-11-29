// 1232. Check If It Is a Straight Line
#include "common.h"

class Solution {
public:
    // Python 里比较相邻两点斜率是否全部相同（竖直线记为 inf）。
    // 这里用交叉相乘精确比较斜率，避免浮点误差，判定结果一致。
    bool checkStraightLine(vector<vector<int>>& coordinates) {
        // 第一对点的差作为基准斜率 (dx0, dy0)
        long long dx0 = coordinates[1][0] - coordinates[0][0];
        long long dy0 = coordinates[1][1] - coordinates[0][1];

        // 计算每两个连续点的斜率，若都相等则这些点在同一条直线上
        for (int i = 2; i < (int)coordinates.size(); i++) {
            long long dx = coordinates[i][0] - coordinates[i - 1][0];
            long long dy = coordinates[i][1] - coordinates[i - 1][1];
            if (dy * dx0 != dy0 * dx) return false; // 竖直线 dx==0 也自然覆盖
        }
        return true;
    }
};
