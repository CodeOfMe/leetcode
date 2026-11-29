// 593. Valid Square
#include "common.h"

class Solution {
    long long dist2(const vector<int>& a, const vector<int>& b) {
        long long dx = (long long)a[0] - b[0];
        long long dy = (long long)a[1] - b[1];
        return dx * dx + dy * dy;
    }

public:
    // 判断四点能否构成非退化正方形：点对距离去重后恰为 2 种且无 0
    bool validSquare(vector<int>& p1, vector<int>& p2, vector<int>& p3, vector<int>& p4) {
        vector<vector<int>> pts = {p1, p2, p3, p4};
        set<long long> dists;
        for (int i = 0; i < 4; i++)
            for (int j = i + 1; j < 4; j++)
                dists.insert(dist2(pts[i], pts[j]));
        return dists.size() == 2 && *dists.begin() != 0;
    }
};
