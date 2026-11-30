// 264. Ugly Number II
import java.util.*;
class Solution {
    public int nthUglyNumber(int n) {
        // 初始化数组、堆和已使用过的数字集合
        List<Integer> arr = new ArrayList<>();
        PriorityQueue<Long> heap = new PriorityQueue<>();
        Set<Long> used = new HashSet<>();
        heap.offer(1L);
        used.add(1L);

        for (int i = 0; i < n; i++) {
            // 从堆中弹出最小的丑数
            long num = heap.poll();
            arr.add((int) num);

            // 对于每个可能的因数（2、3、5），生成新的候选丑数并加入堆和已使用集合
            for (long p : new long[]{2, 3, 5}) {
                long cand = p * num;
                if (!used.contains(cand)) {
                    heap.offer(cand);
                    used.add(cand);
                }
            }
        }

        // 返回第 n 个丑数
        return arr.get(arr.size() - 1);
    }
}
