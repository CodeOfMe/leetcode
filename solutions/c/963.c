// 963. Minimum Area Rectangle II
#include "common.h"

// 最小自由矩形面积：三重枚举顶点 i<j<k，若以 i 为直角顶点
// （向量 i->j 与 i->k 垂直）且第四点存在，则构成矩形，取最小面积。
// 坐标范围 0..500，用网格标记点集合，第四点越界则不存在。
double minAreaFreeRect(int** points, int pointsSize, int* pointsColSize) {
    static bool grid[512][512];
    for (int x = 0; x < 512; x++)
        for (int y = 0; y < 512; y++) grid[x][y] = false;
    int n = pointsSize;
    for (int i = 0; i < n; i++) grid[points[i][0]][points[i][1]] = true;

    double mn = INFINITY;
    for (int i = 0; i < n; i++) {
        int x1 = points[i][0], y1 = points[i][1];
        for (int j = i + 1; j < n; j++) {
            int x2 = points[j][0], y2 = points[j][1];
            for (int k = j + 1; k < n; k++) {
                int x3 = points[k][0], y3 = points[k][1];
                // 检查 i 处是否为直角：(x3-x1)*(x2-x1)+(y3-y1)*(y2-y1)==0
                if ((x3 - x1) * (x2 - x1) + (y3 - y1) * (y2 - y1) != 0) continue;
                int x4 = x3 + (x2 - x1), y4 = y3 + (y2 - y1);
                if (x4 < 0 || x4 > 500 || y4 < 0 || y4 > 500) continue;
                if (!grid[x4][y4]) continue;
                double a1 = sqrt((double)((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
                double a2 = sqrt((double)((x3 - x1) * (x3 - x1) + (y3 - y1) * (y3 - y1)));
                double area = a1 * a2;
                if (area < mn) mn = area;
            }
        }
    }
    return mn < INFINITY ? mn : 0.0;
}
