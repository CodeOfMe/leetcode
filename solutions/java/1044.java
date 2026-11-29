// 1044. Longest Duplicate Substring
import java.util.*;

class Solution {
    // 二分长度 + 滚动哈希（Rabin-Karp），与 Python 思路一致。
    // Python 用 mod 2^63-1；这里用 long 自然溢出（mod 2^64，靠二进制补码），等价写法。
    private boolean test(char[] A, int L, int[] out) {
        long p = 1; // 26^L
        for (int i = 0; i < L; i++) p *= 26;
        long cur = 0;
        for (int i = 0; i < L; i++) cur = cur * 26 + (A[i] - 'a');
        Set<Long> seen = new HashSet<>();
        seen.add(cur);
        int n = A.length;
        for (int i = L; i < n; i++) {
            cur = cur * 26 + (A[i] - 'a') - (long)(A[i - L] - 'a') * p;
            if (seen.contains(cur)) { out[0] = i - L + 1; return true; }
            seen.add(cur);
        }
        return false;
    }

    public String longestDupSubstring(String S) {
        char[] A = S.toCharArray();
        int n = A.length;
        int res = 0, lo = 0, hi = n;
        while (lo < hi) {
            int mi = (lo + hi + 1) / 2;
            int[] pos = new int[1];
            if (test(A, mi, pos)) { lo = mi; res = pos[0]; }
            else hi = mi - 1;
        }
        return S.substring(res, res + lo);
    }
}
