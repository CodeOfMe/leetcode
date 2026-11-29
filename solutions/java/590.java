// 590. N-ary Tree Postorder Traversal
import java.util.*;

class Solution {
    // 用栈做后序遍历：根->子节点入栈，最后整体反转得到后序
    public List<Integer> postorder(Node root) {
        LinkedList<Integer> ret = new LinkedList<>();
        if (root == null) return ret;
        Deque<Node> stack = new ArrayDeque<>();
        stack.push(root);
        while (!stack.isEmpty()) {
            Node node = stack.pop();
            ret.addFirst(node.val);
            // 正序压栈，弹出时即为逆序
            for (Node child : node.children) {
                if (child != null) stack.push(child);
            }
        }
        // addFirst 已使整体反转，等价于后序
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
