// 436. Find Right Interval
import java.util.*;

class Solution {
    // 在按起点排序的数组 [l, r] 内二分查找第一个起点 >= x 的位置，返回原索引
    private int binarySearch(int[][] sorted, int l, int r, int x) {
        int found = -1;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (sorted[mid][0] >= x) {
                r = mid - 1;
                found = mid;
            } else {
                l = mid + 1;
            }
        }
        return found == -1 ? -1 : sorted[found][1];
    }

    // 记录(起点,原索引)按起点排序，对每个区间二分查找右区间
    public int[] findRightInterval(int[][] intervals) {
        int n = intervals.length;
        int[] res = new int[n];
        int[][] sorted = new int[n][2];
        for (int i = 0; i < n; i++) {
            sorted[i][0] = intervals[i][0];
            sorted[i][1] = i;
        }
        Arrays.sort(sorted, (a, b) -> Integer.compare(a[0], b[0]));
        for (int i = 0; i < n; i++) {
            int x = intervals[sorted[i][1]][1]; // 当前区间终点
            res[sorted[i][1]] = binarySearch(sorted, i + 1, n - 1, x);
        }
        return res;
    }
}
