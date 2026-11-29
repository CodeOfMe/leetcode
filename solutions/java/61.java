// 61. Rotate List
import java.util.*;
class Solution {
    public ListNode rotateRight(ListNode head, int k) {
        // 求长度，成环后在断点处断开
        if (head == null || head.next == null || k == 0) return head;
        int len = 1;
        ListNode last = head;
        while (last.next != null) { last = last.next; len++; }
        k %= len;
        if (k == 0) return head;
        ListNode tail = head;
        for (int i = 0; i < len - k - 1; i++) tail = tail.next;
        ListNode start = tail.next;
        tail.next = null;
        last.next = head;
        return start;
    }
}

class ListNode {
    int val;
    ListNode next;
    ListNode() {}
    ListNode(int val) { this.val = val; }
}
