// 587. Erect the Fence
#include "common.h"

// Andrew 单调链：返回点集的凸包顶点，返回按字典序去重后的点列表
class Solution {
    // 计算 OA 和 OB 向量的叉积（三维向量积的 z 分量）
    static long long cross(const vector<int>& o, const vector<int>& a, const vector<int>& b) {
        return (long long)(a[0] - o[0]) * (b[1] - o[1]) - (long long)(a[1] - o[1]) * (b[0] - o[0]);
    }

public:
    vector<vector<int>> outerTrees(vector<vector<int>>& points) {
        // 按字典序排序点集
        sort(points.begin(), points.end(), [](const vector<int>& p, const vector<int>& q) {
            if (p[0] != q[0]) return p[0] < q[0];
            return p[1] < q[1];
        });

        int n = (int)points.size();
        if (n <= 1) return points;

        // 构建下凸包
        vector<vector<int>> lower;
        for (auto& p : points) {
            while (lower.size() >= 2 && cross(lower[lower.size() - 2], lower.back(), p) < 0)
                lower.pop_back();
            lower.push_back(p);
        }
        // 构建上凸包
        vector<vector<int>> upper;
        for (int i = n - 1; i >= 0; i--) {
            while (upper.size() >= 2 && cross(upper[upper.size() - 2], upper.back(), points[i]) < 0)
                upper.pop_back();
            upper.push_back(points[i]);
        }

        // 合并去重
        set<vector<int>> hull;
        for (auto& p : lower) hull.insert(p);
        for (auto& p : upper) hull.insert(p);
        return vector<vector<int>>(hull.begin(), hull.end());
    }
};
