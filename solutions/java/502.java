// 502. IPO
import java.util.*;
class Solution {
    public int findMaximizedCapital(int k, int W, int[] Profits, int[] Capital) {
        // new 为按资本最小堆，pool 为按利润最大堆。每次把 capital<=W 的项目入 pool，
        // 再取最大利润累加到 W。忠实还原 Python 的双堆贪心。
        PriorityQueue<int[]> newh = new PriorityQueue<>((a, b) -> a[0] - b[0]);
        PriorityQueue<Integer> pool = new PriorityQueue<>(Collections.reverseOrder());
        for (int i = 0; i < Capital.length; i++) newh.offer(new int[]{Capital[i], Profits[i]});
        for (int i = 0; i < k; i++) {
            while (!newh.isEmpty() && newh.peek()[0] <= W) {
                pool.offer(newh.poll()[1]);
            }
            if (pool.isEmpty()) break;
            W += pool.poll();
        }
        return W;
    }
}
