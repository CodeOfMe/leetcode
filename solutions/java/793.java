// 793. Preimage Size of Factorial Zeroes Function
import java.util.*;
class Solution {
    // 计算 num! 中因子 5 的个数
    private long count(long num) {
        long cnt = 0;
        while (num != 0) { cnt += num / 5; num /= 5; }
        return cnt;
    }

    // 二分查找最小的 l 使 count(l) >= K，再判断 count(l) 是否恰为 K
    public int preimageSizeFZF(int K) {
        long l = 0, r = Long.MAX_VALUE;        // 2^63 - 1
        while (l < r) {
            long mid = l + (r - l) / 2;        // 避免 l+r 溢出
            if (count(mid) < K) l = mid + 1;
            else r = mid;
        }
        return (count(l) == K) ? (int)(5 - (l % 5)) : 0;
    }
}
