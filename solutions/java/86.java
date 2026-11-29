// 86. Partition List
class ListNode { int val; ListNode next; ListNode(){} ListNode(int v){val=v;} }
class Solution {
    // 分区链表：所有小于 x 的节点排在大于等于 x 的节点之前，保持各自相对顺序
    public ListNode partition(ListNode head, int x) {
        // 两个虚拟头节点，分别串接小于 x 与大于等于 x 的节点
        ListNode lessHead = new ListNode(-1);
        ListNode greatHead = new ListNode(-1);
        ListNode less = lessHead, great = greatHead;

        while (head != null) {
            if (head.val < x) {
                less = less.next = head;
            } else {
                great = great.next = head;
            }
            head = head.next;
        }

        less.next = greatHead.next; // 连接两个链表
        great.next = null;

        return lessHead.next;       // 返回新的头节点
    }
}
