// 659. Split Array into Consecutive Subsequences
import java.util.*;

class Solution {
    public boolean isPossible(int[] nums) {
        // 忠实移植 Python 堆解法：小顶堆存 (n, l)，last 记录每个数字剩余次数。
        PriorityQueue<int[]> heap = new PriorityQueue<>((a, b) -> a[0] != b[0] ? a[0] - b[0] : a[1] - b[1]);
        Map<Integer, Integer> last = new HashMap<>();
        for (int num : nums) {
            last.merge(num, 1, Integer::sum);
            if (!heap.isEmpty() && heap.peek()[0] <= num - 1) {
                if (heap.peek()[0] < num - 1) return false;
                last.merge(num - 1, -1, Integer::sum);
                int[] top = heap.poll();
                if (top[1] == -1) heap.offer(new int[]{num, -2});
                else heap.offer(new int[]{top[0] + 1, top[1] - 1});
            } else if (last.getOrDefault(num - 1, 0) == 0) {
                heap.offer(new int[]{num, -1});
            } else {
                last.merge(num - 1, -1, Integer::sum);
            }
        }
        return heap.isEmpty();
    }
}
