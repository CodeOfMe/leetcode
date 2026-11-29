// 962. Maximum Width Ramp
#include "common.h"
class Solution {
public:
    int maxWidthRamp(vector<int>& A) {
        int n = A.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        stable_sort(idx.begin(), idx.end(), [&](int a, int b) { return A[a] < A[b]; }); // 稳定排序，值相等时按下标升序
        // 忠实还原 Python：排序后逐元素处理，维护最小下标 ind 与答案 mx
        int ind = INT_MAX, mx = 0;
        int i = 0;
        while (i < n) {
            int j = i;
            int lo = idx[i], hi = idx[i];
            while (j + 1 < n && A[idx[j + 1]] == A[idx[i]]) {
                j++;
                lo = min(lo, idx[j]); hi = max(hi, idx[j]);
            }
            int count = j - i + 1;
            for (int t = 0; t < count; t++) {
                if (ind != INT_MAX) mx = max(mx, hi - ind);
                ind = min(ind, lo);
            }
            i = j + 1;
        }
        return mx;
    }
};
