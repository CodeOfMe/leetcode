// 918. Maximum Sum Circular Subarray
import java.util.*;
class Solution {
    public int maxSubarraySumCircular(int[] A) {
        int n = A.length;
        long[] rMx = new long[n + 1];
        Arrays.fill(rMx, Long.MIN_VALUE);
        long lMn = Long.MAX_VALUE, res = Long.MIN_VALUE;
        long lSm = 0, rSm = 0, preSm = 0;
        // 从右向左前缀和，rMx[i] 为从 i 起的最大后缀和
        for (int i = n - 1; i >= 0; i--) {
            rSm += A[i];
            rMx[i] = Math.max(rMx[i + 1], rSm);
        }
        for (int i = 0; i < n; i++) {
            preSm += A[i];
            lMn = Math.min(lMn, lSm);          // 最小子数组和，处理环形边界
            res = Math.max(res, preSm);
            res = Math.max(res, preSm - lMn);
            res = Math.max(res, preSm + rMx[i + 1]);
            lSm += A[i];
        }
        return (int) res;
    }
}
