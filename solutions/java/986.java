// 986. Interval List Intersections
import java.util.*;

class Interval {
    int start, end;
    Interval() { start = 0; end = 0; }
    Interval(int s, int e) { start = s; end = e; }
}

class Solution {
    public List<Interval> intervalIntersection(List<Interval> A, List<Interval> B) {
        List<Interval> res = new ArrayList<>();
        int i = 0, j = 0;
        // 双指针遍历两个有序区间列表
        while (i < A.size() && j < B.size()) {
            Interval a = A.get(i), b = B.get(j);
            int s = Math.max(a.start, b.start);
            int e = Math.min(a.end, b.end);
            if (s <= e) res.add(new Interval(s, e)); // 有交集才加入
            // 谁的右端点小谁后移；相等时两个都后移
            if (a.end < b.end) i++;
            else if (a.end == b.end) { i++; j++; }
            else j++;
        }
        return res;
    }
}
