// 324. 摆动排序 II
import java.util.*;

class Solution {
    // 用大顶堆：先把所有元素放入大顶堆，然后交替填充奇数索引和偶数索引
    public void wiggleSort(int[] nums) {
        PriorityQueue<Integer> heap = new PriorityQueue<>(Collections.reverseOrder());
        for (int v : nums) heap.offer(v);

        // 交替填充奇数索引位置（1, 3, 5...），每次弹出最大值
        for (int i = 1; i < nums.length; i += 2) {
            nums[i] = heap.poll();
        }
        // 交替填充偶数索引位置（0, 2, 4...），每次弹出最大值
        for (int i = 0; i < nums.length; i += 2) {
            nums[i] = heap.poll();
        }
    }
}
