// 430. Flatten a Multilevel Doubly Linked List
import java.util.*;

// 多维双向链表节点
class Node {
    public int val;
    public Node prev;
    public Node next;
    public Node child;
}

class Solution {
    // 用节点栈 DFS 下钻 child 分支，忠实还原 Python 的迭代栈写法
    public Node flatten(Node head) {
        Deque<Node> stack = new ArrayDeque<>();
        Node cur = head, root = head;
        while (!stack.isEmpty() || cur != null) {
            if (cur.child != null) {
                if (cur.next != null) stack.push(cur.next);
                Node newNode = cur.child;
                newNode.prev = cur;
                cur.child = null;
                cur.next = newNode;
                cur = newNode;
            } else if (cur.next == null && !stack.isEmpty()) {
                cur.next = stack.pop();
                cur.next.prev = cur;
                cur = cur.next;
            } else {
                cur = cur.next;
            }
        }
        return root;
    }
}
