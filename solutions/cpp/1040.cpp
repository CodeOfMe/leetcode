// 1040. Moving Stones Until Consecutive II
#include "common.h"

class Solution {
public:
    vector<int> numMovesStonesII(vector<int>& A) {
        sort(A.begin(), A.end());
        int n = A.size();
        // high 取两端留空与去端内部空位的较大者
        int high = max(A[n - 1] - A[0] + 1 - n, A[n - 2] - A[1] + 1);
        int low = n, i = 0;
        // 滑动窗口求最少移动次数
        for (int j = 0; j < n; j++) {
            while (A[j] - A[i] >= n) i++;
            if (j - i + 1 == n - 1 && A[j] - A[i] == n - 2)
                low = min(low, 2);
            else
                low = min(low, n - (j - i + 1));
        }
        return {low, high};
    }
};
