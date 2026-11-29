// 116. Populating Next Right Pointers in Each Node
import java.util.*;

class Solution {
    // 队列层序遍历，记录上一节点及其层级；同层则 prev.next 指向当前
    public Node connect(Node root) {
        if (root == null) return root;
        Deque<Object[]> q = new ArrayDeque<>();
        q.add(new Object[]{root, 1});
        Node prev = null;
        int prevPos = 0;
        while (!q.isEmpty()) {
            Object[] item = q.poll();
            Node curr = (Node) item[0];
            int pos = (int) item[1];
            // 非首个且与上一节点同层，则连接
            if (prev != null && prevPos == pos) prev.next = curr;
            prev = curr;
            prevPos = pos;
            if (curr.left != null) q.add(new Object[]{curr.left, pos + 1});
            if (curr.right != null) q.add(new Object[]{curr.right, pos + 1});
        }
        return root;
    }
}

class Node {
    public int val;
    public Node left;
    public Node right;
    public Node next;
    public Node() {}
    public Node(int _val) { val = _val; }
}
