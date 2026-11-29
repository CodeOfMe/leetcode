// 382. Linked List Random Node
import java.util.*;
class ListNode { int val; ListNode next; ListNode(int v){val=v;} }
class Solution {
    // 初始化时将链表转换为数组 arr
    List<Integer> arr = new ArrayList<>();

    public Solution(ListNode head) {
        ListNode cur = head;  // 遍历链表
        while (cur != null) {
            arr.add(cur.val);
            cur = cur.next;
        }
    }

    public int getRandom() {  // 随机返回 arr 中的一个元素
        return arr.get((int) (Math.random() * arr.size()));
    }
}
