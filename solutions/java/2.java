// 2. Add Two Numbers
import java.util.*;
class ListNode { int val; ListNode next; ListNode(int v){ val = v; } }
class Solution {
    public ListNode addTwoNumbers(ListNode l1, ListNode l2) {
        int left = 0;                        // 进位值
        ListNode dummy = new ListNode(-1);   // 哑节点，用于简化返回结果
        ListNode cur = dummy;
        while (l1 != null || l2 != null || left != 0) {
            int sm = left;                   // 计算当前位的和
            if (l1 != null) sm += l1.val;
            if (l2 != null) sm += l2.val;
            left = sm / 10;                  // 进位
            cur.next = new ListNode(sm % 10);
            cur = cur.next;
            l1 = l1 != null ? l1.next : null;  // 移动指针，准备处理下一位
            l2 = l2 != null ? l2.next : null;
        }
        return dummy.next;                   // 返回真正的头节点
    }
}
