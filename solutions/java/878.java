// 878. Nth Magical Number
import java.util.*;

class Solution {
    private long gcd(long a, long b) {
        while (b != 0) { long t = a % b; a = b; b = t; }
        return a;
    }
    // num 中 A 或 B 的倍数个数（容斥，减去 lcm 的倍数）
    private long count(long num, long A, long B, long C) {
        return num / A + num / B - num / C;
    }

    public int nthMagicalNumber(int n, int a, int b) {
        long N = n, A = a, B = b;
        long C = A * B / gcd(A, B);        // 最小公倍数
        long l = 2, r = Long.MAX_VALUE;    // 2 ** 63 - 1
        while (l < r) {
            long mid = l + (r - l) / 2;    // 避免 l+r 溢出
            if (count(mid, A, B, C) < N) l = mid + 1;
            else r = mid;
        }
        return (int)(l % 1000000007L);
    }
}
