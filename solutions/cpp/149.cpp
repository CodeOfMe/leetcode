// 149. Max Points on a Line
#include "common.h"

class Solution {
public:
    // 计算共线最多的点数：对每个点 p1 用斜率哈希统计
    // 这里用 gcd 归一化的 (dy, dx) 作为斜率键，避免浮点精度问题。
    int maxPoints(vector<vector<int>>& points) {
        unordered_map<long long, int> m;  // 斜率 -> 计数
        unordered_set<long long> roots;   // 已访问点集合(按坐标打包)
        int res = 0;
        int n = (int)points.size();

        auto pack = [](int x, int y) -> long long {
            return ((long long)x << 32) ^ (unsigned int)y;
        };

        for (int i = 0; i < n; i++) {
            long long key = pack(points[i][0], points[i][1]);
            if (roots.count(key)) continue;
            roots.insert(key);
            m.clear();
            int dup = 0, path = 0;

            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                int dy = points[i][1] - points[j][1];
                int dx = points[i][0] - points[j][0];
                long long slopeKey;
                if (dx == 0 && dy == 0) {
                    // 重复点
                    dup++;
                    continue;
                } else if (dx == 0) {
                    // 垂直线
                    slopeKey = LLONG_MIN;
                } else {
                    // 归一化斜率
                    int g = std::gcd(std::abs(dy), std::abs(dx));
                    dy /= g;
                    dx /= g;
                    if (dx < 0) { dy = -dy; dx = -dx; }
                    slopeKey = ((long long)dy << 32) ^ (unsigned int)dx;
                }
                m[slopeKey] = m[slopeKey] + 1;
                if (m[slopeKey] > path) path = m[slopeKey];
            }
            if (path + dup + 1 > res) res = path + dup + 1;
        }
        return res;
    }
};
