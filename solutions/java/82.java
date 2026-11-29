// 82. Remove Duplicates from Sorted List II
class ListNode { int val; ListNode next; ListNode(){} ListNode(int v){val=v;} }
class Solution {
    // 删除链表中所有出现重复的元素，返回不含重复值节点的新链表头结点
    public ListNode deleteDuplicates(ListNode head) {
        ListNode dummy = new ListNode(0); // 哑节点
        dummy.next = head;                // 哑节点指向原链表头结点

        ListNode prev = null;             // 前一个节点
        ListNode prevNum = dummy;         // 前一个节点的前驱节点

        while (head != null) {            // 遍历整个链表
            if (prev != null && prev.val != head.val)
                prevNum = prev;           // 更新前驱节点

            if (prev != null && prev.val == head.val) {
                while (head.next != null && head.next.val == head.val)
                    head = head.next;     // 跳过重复节点
                head = head.next;
                prevNum.next = head;      // 调整指针，跳过重复节点
            }

            prev = head;                  // 更新前一个节点
            if (head != null)
                head = head.next;         // 向后移动当前节点
        }

        return dummy.next;                // 返回新链表的头结点
    }
}
