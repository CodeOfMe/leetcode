// 857. Minimum Cost to Hire K Workers
import java.util.*;

class Solution {
    // 按工资/质量比值排序，维护大小为 K 的最大质量堆
    public double mincostToHireWorkers(int[] quality, int[] wage, int k) {
        int n = quality.length;
        double[][] workers = new double[n][3];   // {ratio, q, w}
        for (int i = 0; i < n; i++) {
            workers[i][0] = (double) wage[i] / quality[i];
            workers[i][1] = quality[i];
            workers[i][2] = wage[i];
        }
        Arrays.sort(workers, (a, b) -> Double.compare(a[0], b[0]));

        // 最大堆保存质量（对应 Python 的负值最小堆）
        PriorityQueue<Integer> heap = new PriorityQueue<>(Collections.reverseOrder());
        double sumq = 0, res = 1e18;   // 对应 float("inf")
        for (double[] wk : workers) {
            double ratio = wk[0];
            int q = (int) wk[1];
            heap.add(q);
            sumq += q;
            if (heap.size() > k) {     // 弹出质量最大的工人
                sumq -= heap.poll();
            }
            if (heap.size() == k)      // 恰好 K 人时更新最小成本
                res = Math.min(res, ratio * sumq);
        }
        return res;
    }
}
