// 143. Reorder List
import java.util.*;

class Solution {
    // 重新排序链表，将节点按顺序交错排列：1->n->2->n-1->...
    public void reorderList(ListNode head) {
        if (head != null) {
            // 将链表节点存入数组
            List<ListNode> arr = new ArrayList<>();
            while (head != null) {
                arr.add(head);
                head = head.next;
            }

            int l = 0, r = arr.size() - 1;
            ListNode dummy = new ListNode(0);
            ListNode prev = dummy;
            // 双指针从两端交替插入
            while (l < r) {
                prev.next = arr.get(l);
                arr.get(l).next = arr.get(r);
                prev = arr.get(r);
                l++; r--;
            }
            // 处理奇数个节点的情况
            if (l == r) prev.next = arr.get(l);
            // 断开重排后的末尾，防止形成环
            arr.get(l).next = null;
        }
    }
}

class ListNode {
    int val;
    ListNode next;
    ListNode(int x) { val = x; }
}
