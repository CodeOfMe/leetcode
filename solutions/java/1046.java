// 1046. Last Stone Weight
import java.util.*;

class Solution {
    // 用最大堆模拟不断取两最重石块相减
    public int lastStoneWeight(int[] stones) {
        PriorityQueue<Integer> pq = new PriorityQueue<>(Collections.reverseOrder());
        for (int s : stones) pq.add(s);
        while (pq.size() > 1) {
            int a = pq.poll();
            int b = pq.poll();
            pq.add(a - b);
        }
        return pq.isEmpty() ? 0 : pq.peek();
    }
}
