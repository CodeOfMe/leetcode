// 391. Perfect Rectangle
import java.util.*;
class Solution {
    // 用哈希表统计每个角点出现次数（key = y 高位拼 x）。完全覆盖时，
    // 最终只应剩四个外角各出现一次，其余内点出现 2 或 4 次，且总面积等于大矩形面积。
    public boolean isRectangleCover(int[][] rectangles) {
        Map<Long, Integer> cnt = new HashMap<>();
        long x1 = Long.MAX_VALUE, y1 = Long.MAX_VALUE, x2 = Long.MIN_VALUE, y2 = Long.MIN_VALUE;
        long area = 0;
        for (int[] r : rectangles) {
            long a = r[0], b = r[1], c = r[2], d = r[3];
            cnt.merge((b << 32) | (a & 0xffffffffL), 1, Integer::sum);
            cnt.merge((d << 32) | (a & 0xffffffffL), 1, Integer::sum);
            cnt.merge((d << 32) | (c & 0xffffffffL), 1, Integer::sum);
            cnt.merge((b << 32) | (c & 0xffffffffL), 1, Integer::sum);
            x1 = Math.min(x1, a); y1 = Math.min(y1, b);
            x2 = Math.max(x2, c); y2 = Math.max(y2, d);
            area += (c - a) * (d - b);
        }
        long[] corners = {
            (y1 << 32) | (x1 & 0xffffffffL),
            (y2 << 32) | (x1 & 0xffffffffL),
            (y2 << 32) | (x2 & 0xffffffffL),
            (y1 << 32) | (x2 & 0xffffffffL)
        };
        for (long k : corners) {
            if (cnt.getOrDefault(k, 0) != 1) return false;
            cnt.remove(k);
        }
        for (int v : cnt.values()) {
            if (v != 2 && v != 4) return false;
        }
        return area == (x2 - x1) * (y2 - y1);
    }
}
