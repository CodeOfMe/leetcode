// 452. Minimum Number of Arrows to Burst Balloons
import java.util.*;
class Solution {
    // 按区间结束位置排序，贪心：起点大于当前箭位置则加一支箭
    public int findMinArrowShots(int[][] points) {
        Arrays.sort(points, (a, b) -> Integer.compare(a[1], b[1]));
        if (points.length == 0) return 0;
        int res = 1;
        int curr = points[0][1];
        for (int[] p : points) {
            if (p[0] > curr) { res++; curr = p[1]; }
        }
        return res;
    }
}
