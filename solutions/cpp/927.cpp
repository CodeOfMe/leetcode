// 927. Three Equal Parts
#include "common.h"
class Solution {
public:
    vector<int> threeEqualParts(vector<int>& A) {
        int n = A.size();
        int sm = accumulate(A.begin(), A.end(), 0);
        if (sm % 3) return {-1, -1};
        int t = sm / 3;
        if (!t) return {0, n - 1};

        // breaks: 先放 0 占位，再依次记录 1 的下标
        vector<int> breaks{0};
        for (int i = 0; i < n; i++) if (A[i]) breaks.push_back(i);

        int i1 = breaks[1], j1 = breaks[t], i2 = breaks[t + 1],
            j2 = breaks[2 * t], i3 = breaks[2 * t + 1], j3 = breaks[3 * t];

        // 三段长度必须一致（对应 Python 切片比较）
        if (j1 - i1 != j2 - i2 || j2 - i2 != j3 - i3) return {-1, -1};
        // 三段 [i1,j1] [i2,j2] [i3,j3] 必须完全相等
        int len = j1 - i1;
        for (int d = 0; d <= len; d++)
            if (!(A[i1 + d] == A[i2 + d] && A[i2 + d] == A[i3 + d]))
                return {-1, -1};

        if (i2 - j1 < n - j3 || i3 - j2 < n - j3) return {-1, -1};
        return {j1 + n - j3 - 1, j2 + n - j3};
    }
};
