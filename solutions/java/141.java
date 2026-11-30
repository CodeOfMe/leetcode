// 141. Linked List Cycle
import java.util.*;

class Solution {
    // 判断链表中是否存在环：快慢指针，慢走一步、快走两步，相遇则有环
    public boolean hasCycle(ListNode head) {
        // 慢指针从头开始，快指针从第二个节点开始（若为空则为 null）
        ListNode slow = head;
        ListNode fast = head == null ? null : head.next;

        while (slow != null && fast != null) {
            if (slow == fast) return true; // 快慢相遇，存在环
            slow = slow.next;
            fast = fast.next == null ? null : fast.next.next;
        }
        // 结束循环后未发现快慢相遇，说明无环
        return false;
    }
}

class ListNode {
    int val;
    ListNode next;
    ListNode(int x) { val = x; }
}
