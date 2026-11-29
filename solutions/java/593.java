// 593. Valid Square
import java.util.*;

class Solution {
    private long dist2(int[] a, int[] b) {
        long dx = (long) a[0] - b[0];
        long dy = (long) a[1] - b[1];
        return dx * dx + dy * dy;
    }

    // 判断四点能否构成非退化正方形：点对距离去重后恰为 2 种且无 0
    public boolean validSquare(int[] p1, int[] p2, int[] p3, int[] p4) {
        int[][] pts = {p1, p2, p3, p4};
        HashSet<Long> dists = new HashSet<>();
        for (int i = 0; i < 4; i++)
            for (int j = i + 1; j < 4; j++)
                dists.add(dist2(pts[i], pts[j]));
        return dists.size() == 2 && !dists.contains(0L);
    }
}
