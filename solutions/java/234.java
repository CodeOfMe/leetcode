// 234. Palindrome Linked List
class Solution {
    // 快慢指针，同时把前半段原地反转，再与后半段逐值比较
    public boolean isPalindrome(ListNode head) {
        ListNode r = head, fast = head, l = null;
        while (fast != null && fast.next != null) {
            fast = fast.next.next;  // 快指针每次走两步
            ListNode nxt = r.next;
            r.next = l;             // 反转当前节点指向前驱
            l = r;
            r = nxt;
        }
        if (fast != null) r = r.next;  // 奇数长度时跳过中间节点

        while (l != null && r != null && l.val == r.val) {
            l = l.next;
            r = r.next;
        }
        return l == null;           // 前半段被全部匹配掉即为回文
    }
}

class ListNode {
    int val;
    ListNode next;
    ListNode(int x) { val = x; }
}
