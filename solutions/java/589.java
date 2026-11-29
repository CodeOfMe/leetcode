// 589. N-ary Tree Preorder Traversal
import java.util.*;

class Solution {
    // 用队列做前序遍历：每次取出队首，依次把子节点插到队首
    public List<Integer> preorder(Node root) {
        List<Integer> ret = new ArrayList<>();
        if (root == null) return ret;
        Deque<Node> q = new ArrayDeque<>();
        q.addLast(root);
        while (!q.isEmpty()) {
            Node node = q.pollFirst();
            ret.add(node.val);
            // 把 children 逆序放到队首，保证从左到右弹出
            for (int i = node.children.size() - 1; i >= 0; i--) {
                q.addFirst(node.children.get(i));
            }
        }
        return ret;
    }
}

class Node {
    public int val;
    public List<Node> children;

    public Node() {}

    public Node(int _val) {
        val = _val;
    }

    public Node(int _val, List<Node> _children) {
        val = _val;
        children = _children;
    }
}
