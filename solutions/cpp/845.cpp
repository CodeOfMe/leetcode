// 845. Longest Mountain in Array
#include "common.h"
class Solution {
public:
    // 枚举山顶 i（比左右邻居都大），向两侧扩展找边界，更新最长山脉长度。
    int longestMountain(vector<int>& A) {
        int res = 0, n = A.size();
        for (int i = 1; i + 1 < n; i++) {
            if (A[i] > A[i - 1] && A[i] > A[i + 1]) {
                int l = i, r = i;
                while (l > 0 && A[l] > A[l - 1]) l--;   // 向左找递增起点
                while (r + 1 < n && A[r] > A[r + 1]) r++; // 向右找递减终点
                res = max(res, r - l + 1);
            }
        }
        return res;
    }
};
