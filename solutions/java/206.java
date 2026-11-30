// 206. Reverse Linked List
class Solution {
    // 递归反转，pre 记录反转时的前驱节点
    private ListNode reverseHelper(ListNode head, ListNode pre) {
        if (head != null) {
            ListNode nex = head.next;        // 记录下一个节点
            head.next = pre;                 // 修改当前节点指向前驱节点
            return nex != null ? reverseHelper(nex, head) : head; // 递归反转剩余链表
        }
        return pre;
    }

    public ListNode reverseList(ListNode head) {
        return reverseHelper(head, null);
    }
}

class ListNode {
    int val;
    ListNode next;
    ListNode(int x) { val = x; }
}
