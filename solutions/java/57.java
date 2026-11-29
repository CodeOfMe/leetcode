// 57. Insert Interval
import java.util.*;
class Solution {
    public List<List<Integer>> insert(int[][] intervals, int[] newInterval) {
        // 先收集完全在左侧的区间，再合并重叠区间，最后拼接右侧
        List<List<Integer>> res = new ArrayList<>();
        int n = intervals.length;
        int i = 0;
        int nl = newInterval[0], nr = newInterval[1];
        for (; i < n; i++) {
            int[] it = intervals[i];
            if (nr < it[0]) {
                break;
            } else if (it[1] < nl) {
                res.add(Arrays.asList(it[0], it[1]));
            } else {
                nl = Math.min(it[0], nl);
                nr = Math.max(it[1], nr);
            }
        }
        res.add(Arrays.asList(nl, nr));
        for (; i < n; i++) {
            res.add(Arrays.asList(intervals[i][0], intervals[i][1]));
        }
        return res;
    }
}
