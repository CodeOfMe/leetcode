// 148. Sort List
import java.util.*;

class Solution {
    public ListNode sortList(ListNode head) {
        // 将链表中的数值提取到列表中
        List<Integer> ls = new ArrayList<>();
        while (head != null) {
            ls.add(head.val);
            head = head.next;
        }

        // 如果列表为空，则返回空链表
        if (ls.isEmpty()) {
            return null;
        }

        ListNode root = head = new ListNode(ls.get(0));  // 初始化根节点和头指针

        // 遍历列表，并构建新的链表
        for (int i = 1; i < ls.size(); i++) {
            head.next = new ListNode(ls.get(i));
            head = head.next;
        }

        return root;
    }
}

class ListNode {
    int val;
    ListNode next;
    ListNode(int x) { val = x; }
}
