// 56. Merge Intervals
import java.util.*;
class Solution {
    // 按起点排序后线性合并重叠区间
    public int[][] merge(int[][] intervals) {
        if (intervals.length == 0) return new int[0][0];

        // 按起点排序
        Arrays.sort(intervals, (a, b) -> Integer.compare(a[0], b[0]));

        List<int[]> res = new ArrayList<>();
        for (int[] interval : intervals) {
            if (res.isEmpty() || res.get(res.size() - 1)[1] < interval[0]) {
                res.add(interval); // 结果为空或与上一个不重叠
            } else {
                // 重叠，与上一个合并
                res.get(res.size() - 1)[1] = Math.max(res.get(res.size() - 1)[1], interval[1]);
            }
        }
        return res.toArray(new int[res.size()][]);
    }

    // 57. Insert Interval：插入新区间后复用 merge 逻辑
    public int[][] insert(int[][] intervals, int[] newInterval) {
        List<int[]> all = new ArrayList<>(Arrays.asList(intervals));
        all.add(newInterval);
        return merge(all.toArray(new int[all.size()][]));
    }
}
