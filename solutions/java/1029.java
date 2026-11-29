// 1029. Two City Scheduling
import java.util.*;

class Solution {
    // 按 |A-B| 升序稳定排序，再从差值最大的人开始贪心分配：
    // 去 A 更便宜且 A 未满，或 B 已满，则去 A。
    public int twoCitySchedCost(int[][] costs) {
        Integer[] order = new Integer[costs.length];
        for (int i = 0; i < costs.length; i++) order[i] = i;
        // 用下标做次级键，复现 Python 稳定排序的次序
        Arrays.sort(order, (i, j) -> {
            int d = Math.abs(costs[i][0] - costs[i][1]) - Math.abs(costs[j][0] - costs[j][1]);
            return d != 0 ? d : i - j;
        });

        int n = costs.length, N = n / 2;
        int a = 0, b = 0, total = 0;
        for (int t = n - 1; t >= 0; t--) {          // 反向遍历：优先处理差值大的
            int[] p = costs[order[t]];
            if ((p[0] <= p[1] && a < N) || b >= N) {
                total += p[0]; a += 1;
            } else {
                total += p[1]; b += 1;
            }
        }
        return total;
    }
}
