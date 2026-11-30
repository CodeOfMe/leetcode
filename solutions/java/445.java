// 445. Add Two Numbers II
import java.util.*;
class ListNode { int val; ListNode next; ListNode(int v){ val = v; } }
class Solution {
    // 用栈反转顺序后从低位相加，复用 l1 节点写回结果（忠实还原 Python）
    public ListNode addTwoNumbers(ListNode l1, ListNode l2) {
        Deque<Integer> s1 = new ArrayDeque<>(), s2 = new ArrayDeque<>(), s3 = new ArrayDeque<>();
        for (ListNode p = l1; p != null; p = p.next) s1.push(p.val);
        for (ListNode p = l2; p != null; p = p.next) s2.push(p.val);

        if (s1.size() < s2.size()) { // 保证 s1 不短于 s2
            Deque<Integer> t = s1; s1 = s2; s2 = t;
            ListNode tl = l1; l1 = l2; l2 = tl;
        }

        int residual = 0; // 进位
        while (!s1.isEmpty()) {
            int temp = s1.pop() + residual;
            if (!s2.isEmpty()) temp += s2.pop();
            s3.push(temp % 10);
            residual = temp / 10;
        }

        ListNode head = new ListNode(1); head.next = l1;
        ListNode p = l1;
        while (!s3.isEmpty()) { p.val = s3.pop(); p = p.next; }
        return residual == 1 ? head : head.next;
    }
}
