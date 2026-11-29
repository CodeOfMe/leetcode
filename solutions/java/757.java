// 757. Set Intersection Size At Least Two
import java.util.*;
class Solution {
    public int intersectionSizeTwo(int[][] intervals) {
        // 按区间结束位置升序排序，贪心维护已选整数集合 solution（升序）
        Arrays.sort(intervals, (a, b) -> a[1] != b[1] ? a[1] - b[1] : a[0] - b[0]);
        List<Integer> solution = new ArrayList<>();
        for (int[] iv : intervals) {
            int start = iv[0], end = iv[1];
            int n = solution.size();
            if (n == 0 || solution.get(n - 1) < start) {
                // 区间内一个已选数都没有：补两个
                solution.add(end - 1);
                solution.add(end);
            } else if (solution.get(n - 2) < start) {
                // 只有一个已选数落在区间内：再补一个
                solution.add(end);
            }
        }
        return solution.size();
    }
}
