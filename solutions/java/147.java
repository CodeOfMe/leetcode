// 147. Insertion Sort List
import java.util.*;

class Solution {
    // 使用插入排序对链表进行排序
    public ListNode insertionSortList(ListNode head) {
        // ref 用 Integer.MIN_VALUE 充当 -inf 哨兵
        ListNode ref = new ListNode(Integer.MIN_VALUE);
        ref.next = head;
        int n = 0;

        while (head != null) {
            // 创建新的节点并初始化
            ListNode inserted = new ListNode(head.val);
            ListNode curr = ref.next;
            ListNode prev = ref;
            n = n + 1;

            // 遍历已排序部分，找到插入位置
            for (int i = 0; i < n - 1; i++) {
                if (inserted.val < curr.val) {
                    prev.next = inserted;
                    inserted.next = curr;
                    // 如果是最后一个节点，则断开链表
                    if (i >= n - 2) curr.next = null;
                    break;
                } else {
                    prev = curr;
                    curr = curr.next;
                }
            }
            // 移动未排序部分的头指针
            head = head.next;
        }

        return ref.next;
    }
}

class ListNode {
    int val;
    ListNode next;
    ListNode(int x) { val = x; }
}
