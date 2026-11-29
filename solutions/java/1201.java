// 1201. Ugly Number III
import java.util.*;
class Solution {
    private long gcd(long a, long b) { return b == 0 ? a : gcd(b, a % b); }

    // 二分查找第 n 个能被 a/b/c 任一整除的丑数
    public int nthUglyNumber(int n, int a, int b, int c) {
        long A = a, B = b, C = c;
        long ab = A * B / gcd(A, B);
        long ac = A * C / gcd(A, C);
        long bc = B * C / gcd(B, C);
        long abc = ab * C / gcd(ab, C);

        long l = 1, r = 2000000000L;
        while (l < r) {
            long mid = (l + r) / 2;
            long cnt = mid / A + mid / B + mid / C - mid / ab - mid / ac - mid / bc + mid / abc;
            if (cnt < n) l = mid + 1; else r = mid;
        }
        return (int)l;
    }
}
