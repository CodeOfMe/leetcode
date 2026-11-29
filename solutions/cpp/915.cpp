// 915. Partition Array into Disjoint Intervals
#include "common.h"

class Solution {
public:
    int partitionDisjoint(vector<int>& A) {
        // lMax 记录左端到 i 的最大值，rMin 记录 i 到右端的最小值
        int n = (int)A.size();
        vector<int> lMax(n), rMin(n);
        int mx = INT_MIN, mn = INT_MAX;
        for (int i = 0; i < n; i++) { mx = max(mx, A[i]); lMax[i] = mx; }
        for (int i = n - 1; i >= 0; i--) { mn = min(mn, A[i]); rMin[i] = mn; }
        for (int i = 0; i < n - 1; i++) {
            if (lMax[i] <= rMin[i + 1]) return i + 1;
        }
        return n;
    }
};
