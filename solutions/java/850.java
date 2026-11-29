// 850. Rectangle Area II
import java.util.*;

class Solution {
    // 扫描线：按 y 处理矩形上下边界事件，count 维护每个 x 区间的覆盖次数
    public int rectangleArea(int[][] rectangles) {
        // 收集所有 x 边界点，外加 0，排序去重
        ArrayList<Long> tmp = new ArrayList<>();
        tmp.add(0L);
        for (int[] r : rectangles) { tmp.add((long) r[0]); tmp.add((long) r[2]); }
        Collections.sort(tmp);
        long[] xs = new long[tmp.size()];
        int xn = 0;
        Long prev = null;
        for (long v : tmp) {
            if (prev == null || v != prev) { xs[xn++] = v; prev = v; }
        }

        int[] count = new int[xn + 1];

        // 事件 {y, x1, x2, sig}
        long[][] L = new long[2 * rectangles.length][4];
        int en = 0;
        for (int[] r : rectangles) {
            L[en++] = new long[]{r[1], r[0], r[2], 1};
            L[en++] = new long[]{r[3], r[0], r[2], -1};
        }
        Arrays.sort(L, (a, b) -> {
            for (int i = 0; i < 4; i++) if (a[i] != b[i]) return Long.compare(a[i], b[i]);
            return 0;
        });

        final long MOD = 1000000007L;
        long curY = 0, curXSum = 0, area = 0;
        for (long[] ev : L) {
            long y = ev[0], x1 = ev[1], x2 = ev[2];
            int sig = (int) ev[3];
            area = (area + (y - curY) % MOD * (curXSum % MOD)) % MOD;
            curY = y;

            int i1 = idx(xs, xn, x1), i2 = idx(xs, xn, x2);
            for (int i = i1; i < i2; i++) count[i] += sig;

            curXSum = 0;
            for (int i = 0; i + 1 < xn; i++)
                if (count[i] != 0) curXSum += xs[i + 1] - xs[i];
        }
        return (int) area;
    }

    // 在升序去重数组 xs[0..n) 中找 v 的下标（v 一定存在）
    private int idx(long[] xs, int n, long v) {
        int lo = 0, hi = n - 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (xs[mid] == v) return mid;
            if (xs[mid] < v) lo = mid + 1; else hi = mid - 1;
        }
        return -1;
    }
}
