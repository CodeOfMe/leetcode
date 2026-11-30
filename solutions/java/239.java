// 239. Sliding Window Maximum
import java.util.*;
class Solution {
    public List<Integer> maxSlidingWindow(int[] nums, int k) {
        Map<Integer, Integer> cnt = new HashMap<>(); // 统计元素出现次数
        PriorityQueue<Integer> heap = new PriorityQueue<>(Collections.reverseOrder()); // 最大堆
        List<Integer> res = new ArrayList<>();

        for (int i = 0; i < nums.length; i++) {
            int num = nums[i];
            heap.offer(num);                         // 当前数入堆，并更新计数
            cnt.merge(num, 1, Integer::sum);

            // 懒删除：堆顶若已不在窗口内（计数为 0）则弹出
            while (cnt.getOrDefault(heap.peek(), 0) == 0) heap.poll();

            if (i >= k - 1) {
                res.add(heap.peek());                // 堆顶即窗口最大值
                cnt.merge(nums[i - k + 1], -1, Integer::sum); // 移出窗口最左元素
            }
        }
        return res;
    }
}
