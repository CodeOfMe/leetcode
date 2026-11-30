// 218. The Skyline Problem
import java.util.*;
class Solution {
    // 事件法：开始事件 (L,-H,R)，结束事件 (R,0,0)，按 (x,negH) 排序，优先队列维护当前最高楼。
    public List<List<Integer>> getSkyline(int[][] buildings) {
        List<long[]> events = new ArrayList<>();
        for (int[] b : buildings) events.add(new long[]{b[0], -(long)b[2], b[1]});
        for (int[] b : buildings) events.add(new long[]{b[1], 0, 0});
        // Python tuple 排序：先 x 再 negH（0=结束事件排在同 x 的开始事件之后）
        events.sort((a, c) -> {
            if (a[0] != c[0]) return Long.compare(a[0], c[0]);
            return Long.compare(a[1], c[1]);
        });
        List<List<Integer>> res = new ArrayList<>();
        // 小顶堆按 (negH, R)，堆顶是当前最高（negH 最小）
        PriorityQueue<long[]> hp = new PriorityQueue<>((a, c) -> {
            if (a[0] != c[0]) return Long.compare(a[0], c[0]);
            return Long.compare(a[1], c[1]);
        });
        hp.offer(new long[]{0, Long.MAX_VALUE}); // 哨兵
        long lastH = 0; // res[-1][1] 初值
        for (long[] e : events) {
            long x = e[0], negH = e[1], R = e[2];
            while (x >= hp.peek()[1]) hp.poll();
            if (negH != 0) hp.offer(new long[]{negH, R});
            if (lastH + hp.peek()[0] != 0) {
                res.add(Arrays.asList((int) x, (int) (-hp.peek()[0])));
                lastH = -hp.peek()[0];
            }
        }
        return res;
    }
}
