// 1005. Largest Sum of Array After K Negations
import java.util.*;

class Solution {
    public int largestSumAfterKNegations(int[] A, int K) {
        // 将数组转换为最小堆，以便高效地获取最负元素
        PriorityQueue<Integer> pq = new PriorityQueue<>();
        for (int v : A) pq.add(v);

        for (int i = 0; i < K; i++) {
            int val = pq.poll();   // 弹出并处理最负的元素
            pq.offer(-val);        // 推入其相反数
        }

        int sum = 0;
        for (int v : pq) sum += v; // 返回堆中所有元素之和
        return sum;
    }
}
