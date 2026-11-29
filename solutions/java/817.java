// 817. Components in Linked List
import java.util.*;

class ListNode {
    int val;
    ListNode next;
    ListNode(int x) { val = x; }
}

class Solution {
    // 统计链表里“连续在 G 中的节点段”的个数：遇到一段 G 节点算一个连通分量
    public int numComponents(ListNode head, int[] G) {
        Set<Integer> setG = new HashSet<>();
        for (int v : G) setG.add(v);
        int numConnected = 0;
        while (head != null) {
            if (!setG.contains(head.val)) {
                head = head.next;
                continue;
            }
            while (head != null && setG.contains(head.val)) head = head.next;
            numConnected += 1;
        }
        return numConnected;
    }
}
