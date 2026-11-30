// 275. H-Index II
#include "common.h"
class Solution {
public:
    int hIndex(vector<int>& citations) {
        // 已排序数组，二分查找最大 h 指数
        int l = 0, r = (int)citations.size() - 1, res = 0;
        while (l <= r) {
            int mid = (l + r) / 2;
            // 检查 mid 位置是否满足 h 指数条件
            if ((int)citations.size() - mid <= citations[mid]) {
                res = (int)citations.size() - mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return res;
    }
};
