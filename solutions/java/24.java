// 24. Swap Nodes in Pairs
import java.util.*;
class ListNode { int val; ListNode next; ListNode(int v){ val = v; } }
class Solution {
    public ListNode swapPairs(ListNode head) {
        // 交换链表中每两个相邻节点（递归实现）
        if (head == null || head.next == null) return head; // 链表为空或只有一个节点，直接返回

        ListNode first = head.next;            // 第一个要交换的节点
        ListNode second = head;                // 当前节点
        second.next = swapPairs(first.next);   // 递归处理下一个 pair
        first.next = second;                   // 完成当前 pair 的交换

        return first;                          // 返回新的头节点
    }
}
