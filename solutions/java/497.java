// 497. Random Point in Non-overlapping Rectangles
import java.util.*;
class Solution {
    // ranges 为各矩形面积前缀和；pick 时随机取 t 定位矩形，再在矩形内随机取点。
    private int[][] rects;
    private long[] ranges;
    private long sm = 0;
    private Random rnd = new Random();

    public Solution(int[][] rects) {
        this.rects = rects;
        ranges = new long[rects.length];
        for (int i = 0; i < rects.length; i++) {
            long w = (long) rects[i][2] - rects[i][0] + 1;
            long h = (long) rects[i][3] - rects[i][1] + 1;
            sm += w * h;
            ranges[i] = sm;
        }
    }

    public int[] pick() {
        long t = (long) (rnd.nextDouble() * sm) + 1; // [1, total]
        int lo = 0, hi = rects.length - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (ranges[mid] >= t) hi = mid;
            else lo = mid + 1;
        }
        int[] r = rects[lo];
        int x1 = r[0], y1 = r[1], x2 = r[2], y2 = r[3];
        int x = x1 + rnd.nextInt(x2 - x1 + 1);
        int y = y1 + rnd.nextInt(y2 - y1 + 1);
        return new int[]{x, y};
    }
}
