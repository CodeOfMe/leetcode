// 798. Smallest Rotation with Highest Score
#include "common.h"
class Solution {
public:
    // change 数组做差分，前缀和后取最大值下标。
    int bestRotation(vector<int>& A) {
        int N = A.size();
        vector<int> change(N, 1);
        for (int i = 0; i < N; i++) {
            int idx = (i - A[i] + 1) % N;
            if (idx < 0) idx += N;  // Python 的 % 结果非负
            change[idx] -= 1;
        }
        for (int i = 1; i < N; i++) change[i] += change[i - 1];
        return (int)(max_element(change.begin(), change.end()) - change.begin());
    }
};
