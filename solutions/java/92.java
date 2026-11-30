// 92. Reverse Linked List II
class ListNode {
    int val;
    ListNode next;
    ListNode() {}
    ListNode(int val) { this.val = val; }
}

class Solution {
    // 反转链表中第 m 到第 n 个节点（1-indexed），返回新的头结点
    public ListNode reverseBetween(ListNode head, int m, int n) {
        // 虚拟头节点，方便处理边界情况
        ListNode dummy = new ListNode(0);
        dummy.next = head;

        if (m == n) return dummy.next; // 区间相同，无需反转

        // 走到区间的前驱节点
        ListNode headLeft = dummy;
        for (int i = 1; i < m; i++) headLeft = headLeft.next;

        // 区间头节点，反转后它会变成区间尾节点
        ListNode right = headLeft.next;

        // 头插法：把区间尾节点之后的节点逐个摘下来，插到区间头节点之前
        for (int i = m; i < n; i++) {
            ListNode nxt = right.next;
            right.next = nxt.next;
            nxt.next = headLeft.next;
            headLeft.next = nxt;
        }

        return dummy.next;
    }
}
