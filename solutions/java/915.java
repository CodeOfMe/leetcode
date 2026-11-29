// 915. Partition Array into Disjoint Intervals
import java.util.*;
class Solution {
    public int partitionDisjoint(int[] A) {
        // lMax 记录左端到 i 的最大值，rMin 记录 i 到右端的最小值
        int n = A.length;
        int[] lMax = new int[n];
        int[] rMin = new int[n];
        int mx = Integer.MIN_VALUE, mn = Integer.MAX_VALUE;
        for (int i = 0; i < n; i++) { mx = Math.max(mx, A[i]); lMax[i] = mx; }
        for (int i = n - 1; i >= 0; i--) { mn = Math.min(mn, A[i]); rMin[i] = mn; }
        for (int i = 0; i < n - 1; i++) {
            if (lMax[i] <= rMin[i + 1]) return i + 1;
        }
        return n;
    }
}
