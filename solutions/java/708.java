// 708. Insert into a Sorted Circular Linked List
import java.util.*;
class Solution {
    public Node insert(Node head, int insertVal) {
        if (head == null) {
            Node node = new Node(insertVal);
            node.next = node;
            return node;
        }
        Node root = head, mn, mx;
        mn = new Node(Integer.MAX_VALUE);
        mx = new Node(Integer.MIN_VALUE);
        while (true) {
            if (head.val > mx.val) mx = head;
            if (head.val < mn.val) mn = head;
            if ((head.val <= insertVal && insertVal <= head.next.val) ||
                (insertVal >= head.val && head.val > head.next.val)) {
                Node node = new Node(insertVal);
                node.next = head.next;
                head.next = node;
                return root;
            }
            head = head.next;
            if (head == root) break;
        }
        Node node = new Node(insertVal);
        if (insertVal > mx.val) {
            node.next = mx.next;
            mx.next = node;
        } else {
            node.next = mn.next;
            mn.next = node;
            int t = mn.val; mn.val = node.val; node.val = t;
        }
        return root;
    }
}

class Node {
    public int val;
    public Node next;
    public Node(int v) { val = v; }
}
