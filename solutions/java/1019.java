// 1019. Next Greater Node In Linked List
import java.util.*;
class Solution {
    // 用最小堆（按节点值）找每个节点的下一个更大值，对应 Python heapq 解法。
    public int[] nextLargerNodes(ListNode head) {
        // 堆元素：{value, index}，TreeMap/PriorityQueue 按 value 小顶
        PriorityQueue<int[]> heap = new PriorityQueue<>((a, b) -> a[0] - b[0]);
        List<Integer> res = new ArrayList<>();
        int j = 0;
        for (ListNode p = head; p != null; p = p.next) {
            res.add(0);
            while (!heap.isEmpty() && heap.peek()[0] < p.val) {
                int idx = heap.poll()[1];
                res.set(idx, p.val);
            }
            heap.offer(new int[]{p.val, j});
            j++;
        }
        int[] out = new int[res.size()];
        for (int i = 0; i < out.length; i++) out[i] = res.get(i);
        return out;
    }
}

class ListNode {
    int val;
    ListNode next;
    ListNode(int x) { val = x; }
}
