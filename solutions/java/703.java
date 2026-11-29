// 703. Kth Largest Element in a Stream
import java.util.*;
class KthLargest {
    // 小顶堆，维护前 k 大的元素，堆顶即第 k 大
    PriorityQueue<Integer> pool;
    int k;

    public KthLargest(int k, int[] nums) {
        this.k = k;
        pool = new PriorityQueue<>();
        for (int v : nums) pool.add(v);
        while (pool.size() > k) pool.poll();
    }

    public int add(int val) {
        if (pool.size() < k) {
            pool.offer(val);
        } else if (!pool.isEmpty() && val > pool.peek()) {
            pool.poll();
            pool.offer(val);
        }
        return pool.peek();
    }
}
