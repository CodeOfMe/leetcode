// 19. Remove Nth Node From End of List
import java.util.*;
class ListNode { int val; ListNode next; ListNode(int v){ val = v; } }
class Solution {
    public ListNode removeNthFromEnd(ListNode head, int n) {
        // 哑结点 + 节点列表，定位倒数第 n 个节点的前驱后跳过它
        ListNode dummy = new ListNode(0);
        dummy.next = head;
        List<ListNode> arr = new ArrayList<>();
        arr.add(dummy);
        ListNode cur = head;
        while (cur != null) { arr.add(cur); cur = cur.next; }
        // 倒数第 n 个节点的前驱是 arr[size-n-1]
        ListNode pre = arr.get(arr.size() - n - 1);
        pre.next = pre.next.next;
        return dummy.next;
    }
}
