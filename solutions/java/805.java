// 805. Split Array With Same Average
import java.util.*;
class Solution {
    int[] A;
    int n;
    Map<Long, Integer> notFound;

    public boolean splitArraySameAverage(int[] A) {
        this.A = A;
        n = A.length;
        notFound = new HashMap<>();
        int s = 0;
        for (int x : A) s += x;
        // 只有当 s * i % n == 0 时才可能出现整数平均值，target 用整数精确表示
        for (int i = 1; i <= n / 2; i++) {
            if (s * i % n == 0) {
                if (find(s * i / n, i, 0)) return true;
            }
        }
        return false;
    }

    private boolean find(int target, int k, int i) {
        long key = ((long) target << 32) ^ k;
        Integer cached = notFound.get(key);
        if (cached != null && cached <= i) return false;
        if (k == 0) return target == 0;
        if (k + i > n) return false;
        boolean res = find(target - A[i], k - 1, i + 1) || find(target, k, i + 1);
        if (!res) {
            int cur = notFound.getOrDefault(key, n);
            notFound.put(key, Math.min(cur, i));
        }
        return res;
    }
}
