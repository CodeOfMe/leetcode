// 891. Sum of Subsequence Widths
import java.util.*;
class Solution {
    public int sumSubseqWidths(int[] A) {
        Arrays.sort(A);                            // 排序
        final long MOD = 1000000007L;
        long res = 0;
        int n = A.length;
        for (int i = 0; i < n; i++) {
            res *= 2;                              // res *= 2
            res -= A[i];                           // res -= A[i]
            res += A[n - 1 - i];                   // res += A[~i]
            res %= MOD;
        }
        res %= MOD; if (res < 0) res += MOD;       // 与 Python 取模对齐，结果非负
        return (int) res;
    }
}
