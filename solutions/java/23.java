// 23. Merge k Sorted Lists
import java.util.*;
class ListNode { int val; ListNode next; ListNode(int v){ val = v; } }
class Solution {
    public ListNode mergeKLists(ListNode[] lists) {
        // 收集所有节点，按 val 排序后重新串接成新链表
        List<ListNode> nodes = new ArrayList<>();
        for (ListNode li : lists)
            for (ListNode p = li; p != null; p = p.next) nodes.add(p);
        nodes.sort((a, b) -> a.val - b.val);
        for (int i = 0; i + 1 < nodes.size(); i++) nodes.get(i).next = nodes.get(i + 1);
        if (!nodes.isEmpty()) nodes.get(nodes.size() - 1).next = null;
        return nodes.isEmpty() ? null : nodes.get(0); // 返回合并后的链表头部
    }
}
