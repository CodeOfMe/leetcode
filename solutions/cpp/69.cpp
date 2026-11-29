// 69. Sqrt(x)
#include "common.h"
class Solution {
public:
    int mySqrt(int x) {
        // 二分查找平方根向下取整
        long long l = 0, r = x;
        while (l <= r) {
            long long mid = (l + r) / 2;
            if (mid * mid <= x) l = mid + 1;
            else r = mid - 1;
        }
        return (int)(l - 1);
    }
};
