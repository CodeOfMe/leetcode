// 786. Kth Smallest Prime Fraction
import java.util.*;
class Solution {
    // 用最小堆枚举分数，返回第 K 小的质分数 [分子, 分母]
    public int[] kthSmallestPrimeFraction(int[] A, int K) {
        int n = A.length;
        // 堆元素：double[]{分数值, l, r}，自然顺序即最小堆
        PriorityQueue<double[]> heap = new PriorityQueue<>(Comparator.comparingDouble(a -> a[0]));
        Set<Long> used = new HashSet<>();

        heap.offer(new double[]{(double) A[0] / A[n - 1], 0, n - 1});
        used.add(key(0, n - 1, n));

        int l = 0, r = n - 1;
        for (int i = 0; i < K; i++) {
            if (heap.isEmpty()) break;            // 堆空则结束
            double[] cur = heap.poll();
            l = (int) cur[1]; r = (int) cur[2];

            // 左侧下一个分数组合 (l+1, r)
            if (l + 1 < r && !used.contains(key(l + 1, r, n))) {
                heap.offer(new double[]{(double) A[l + 1] / A[r], l + 1, r});
                used.add(key(l + 1, r, n));
            }
            // 右侧上一个分数组合 (l, r-1)
            if (l < r - 1 && !used.contains(key(l, r - 1, n))) {
                heap.offer(new double[]{(double) A[l] / A[r - 1], l, r - 1});
                used.add(key(l, r - 1, n));
            }
        }
        return new int[]{A[l], A[r]};
    }

    private long key(int l, int r, int n) { return (long) l * n + r; }
}
