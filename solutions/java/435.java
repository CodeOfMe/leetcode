// 435. Non-overlapping Intervals
import java.util.*;

class Solution {
    // 按结束时间排序后贪心：重叠就移除，否则更新当前终点
    public int eraseOverlapIntervals(int[][] intervals) {
        Arrays.sort(intervals, (a, b) -> Integer.compare(a[1], b[1]));

        int res = 0;
        long curr = Long.MIN_VALUE; // 负无穷，确保第一个区间被选中
        for (int[] iv : intervals) {
            if (curr > iv[0]) {
                res++;          // 有重叠，增加移除数
            } else {
                curr = iv[1];   // 更新当前终点
            }
        }
        return res;
    }
}
