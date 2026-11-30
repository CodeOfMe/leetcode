// 963. Minimum Area Rectangle II
#include "common.h"
class Solution {
public:
    // 最小自由矩形面积：三重枚举顶点 i<j<k，若以 i 为直角顶点
    // （向量 i->j 与 i->k 垂直）且第四点存在，则构成矩形，取最小面积。
    double minAreaFreeRect(vector<vector<int>>& points) {
        unordered_set<long long> st;
        for (auto& p : points) st.insert(((long long)p[0] << 32) | (unsigned int)p[1]);
        int n = points.size();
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
                    if (!st.count(((long long)x4 << 32) | (unsigned int)y4)) continue;
                    double a1 = sqrt((double)((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
                    double a2 = sqrt((double)((x3 - x1) * (x3 - x1) + (y3 - y1) * (y3 - y1)));
                    mn = min(mn, a1 * a2);
                }
            }
        }
        return mn < INFINITY ? mn : 0.0;
    }
};
