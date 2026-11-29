// 871. Minimum Number of Refueling Stops
import java.util.*;
class Solution {
    // 忠实还原 Python 的堆解法：状态 (refill, -fuel, pos, index)，按 refill 作小顶堆
    public int minRefuelStops(int target, int startFuel, int[][] stations) {
        // 元素 int[]{refill, negFuel, pos, index}，按 refill 排序的小顶堆
        PriorityQueue<long[]> q = new PriorityQueue<>((x, y) -> {
            if (x[0] != y[0]) return Long.compare(x[0], y[0]);
            return Long.compare(x[1], y[1]);
        });
        Set<String> memo = new HashSet<>();
        q.offer(new long[]{0, -startFuel, 0, 0});
        int n = stations.length;

        while (!q.isEmpty()) {
            long[] cur = q.poll();
            int refill = (int) cur[0];
            long fuel = -cur[1];
            int pos = (int) cur[2], index = (int) cur[3];
            if (index == n && fuel - (target - pos) >= 0) return refill;
            else {
                int sPos = stations[index][0], add = stations[index][1];
                String key = index + "," + refill;
                if (!memo.contains(key) && fuel - (sPos - pos) >= 0) {
                    memo.add(key);
                    // 加油
                    q.offer(new long[]{refill + 1, -(fuel - (sPos - pos) + add), sPos, index + 1});
                    // 不加油
                    q.offer(new long[]{refill, -(fuel - (sPos - pos)), sPos, index + 1});
                }
            }
        }
        return -1;
    }
}
