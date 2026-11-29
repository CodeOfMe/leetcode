// 1232. Check If It Is a Straight Line
#include "common.h"

// Python 里比较相邻两点斜率是否全部相同（竖直线记为 inf）。
// 这里用交叉相乘 (dy1*dx2 == dy2*dx1) 精确比较斜率，避免浮点误差，判定结果一致。
bool checkStraightLine(int** coordinates, int coordinatesSize, int* coordinatesColSize) {
    (void)coordinatesColSize;
    // 第一对点的差作为基准斜率 (dx0, dy0)
    int dx0 = coordinates[1][0] - coordinates[0][0];
    int dy0 = coordinates[1][1] - coordinates[0][1];

    // 计算每两个连续点的斜率，如果所有斜率都相等，则这些点在同一条直线上
    for (int i = 2; i < coordinatesSize; i++) {
        int dx = coordinates[i][0] - coordinates[i - 1][0];
        int dy = coordinates[i][1] - coordinates[i - 1][1];
        // dy/dx == dy0/dx0  <=>  dy*dx0 == dy0*dx（竖直线 dx==0 也自然覆盖）
        if ((long long)dy * dx0 != (long long)dy0 * dx) return false;
    }
    return true;
}
