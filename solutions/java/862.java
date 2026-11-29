// 862. Shortest Subarray with Sum at Least K
import java.util.*;
class Solution {
    // 忠实还原 Python 的堆解法：堆按 (前缀和, 下标) 排序
    public int shortestSubarray(int[] A, int K) {
        PriorityQueue<long[]> heap = new PriorityQueue<>(
            (x, y) -> x[0] != y[0] ? Long.compare(x[0], y[0]) : Long.compare(x[1], y[1]));
        long l = 1L << 60, sm = 0;   // l 初始化为 inf
        heap.offer(new long[]{0, -1}); // 初始 (0, -1) 处理边界

        for (int i = 0; i < A.length; i++) {
            sm += A[i];               // 累加前缀和
            long dif = sm - K;        // 目标差值
            // 堆顶满足条件或长度不再更优时弹出并更新最小长度
            while (!heap.isEmpty() && (heap.peek()[0] <= dif || (long) i - heap.peek()[1] >= l)) {
                long[] top = heap.poll();
                if ((long) i - top[1] < l) l = (long) i - top[1];
            }
            heap.offer(new long[]{sm, i}); // 当前前缀和入堆
        }
        return l == (1L << 60) ? -1 : (int) l;
    }
}
