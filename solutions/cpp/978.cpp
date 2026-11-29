// 978. Longest Turbulent Subarray
#include "common.h"
class Solution {
public:
    int maxTurbulenceSize(vector<int>& A) {
        int n = (int)A.size();
        if (n == 0) return 0;
        // 记录每对相邻元素是否成升序
        vector<bool> arr;
        for (int i = 1; i < n; i++) arr.push_back(A[i - 1] < A[i]);
        int cur = 1 + (n > 1), mx = cur;
        for (int i = 1; i < (int)arr.size(); i++) {
            if (A[i] != A[i + 1] && arr[i] != arr[i - 1]) { cur++; mx = max(mx, cur); }
            else cur = 2;
        }
        return mx;
    }
};
