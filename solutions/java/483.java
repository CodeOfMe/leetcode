// 483. Smallest Good Base
import java.util.*;
class Solution {
    static long ipow(long base, int exp) {
        long r = 1;
        for (int i = 0; i < exp; i++) r *= base;
        return r;
    }

    // 对 m 从 log2(n) 递减，k = floor(n^(1/m))，检查等比求和 (k^(m+1)-1)/(k-1) 是否等于 n
    public String smallestGoodBase(String n) {
        long N = Long.parseLong(n);
        int maxm = (int)(Math.log((double)N) / Math.log(2.0));
        for (int m = maxm; m >= 2; m--) {
            long k = (long)Math.pow((double)N, 1.0 / m);
            if (k < 2) continue;
            // 校正浮点误差：尝试 k-1, k, k+1
            for (long kk = k - 1; kk <= k + 1; kk++) {
                if (kk < 2) continue;
                long num = ipow(kk, m + 1) - 1;
                long den = kk - 1;
                if (den > 0 && num % den == 0 && num / den == N) {
                    return Long.toString(kk);
                }
            }
        }
        return Long.toString(N - 1);
    }
}
