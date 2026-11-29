// 160. Intersection of Two Linked Lists
import java.util.*;

class Solution {
    public ListNode getIntersectionNode(ListNode headA, ListNode headB) {
        ListNode r1 = headA, r2 = headB;
        int l1 = 0, l2 = 0;
        while (headA != null) { headA = headA.next; l1++; }
        while (headB != null) { headB = headB.next; l2++; }
        while (l1 > l2) { r1 = r1.next; l1--; }
        while (l2 > l1) { r2 = r2.next; l2--; }
        while (r1 != r2) { r1 = r1.next; r2 = r2.next; }
        return r1;
    }
}

class ListNode {
    int val;
    ListNode next;
    ListNode(int x) { val = x; }
}
