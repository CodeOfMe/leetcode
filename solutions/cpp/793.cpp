// 793. Preimage Size of Factorial Zeroes Function
#include "common.h"
class Solution {
public:
    // 计算 num! 中因子 5 的个数
    long long count(long long num) {
        long long cnt = 0;
        while (num) { cnt += num / 5; num /= 5; }
        return cnt;
    }

    // 二分查找最小的 l 使 count(l) >= K，再判断 count(l) 是否恰为 K
    int preimageSizeFZF(int K) {
        long long l = 0, r = (1LL << 63) - 1;      // 2^63 - 1
        while (l < r) {
            long long mid = l + (r - l) / 2;       // 避免 l+r 溢出
            if (count(mid) < K) l = mid + 1;
            else r = mid;
        }
        return (count(l) == K) ? (int)(5 - (l % 5)) : 0;
    }
};
