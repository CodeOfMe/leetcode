// 429. N-ary Tree Level Order Traversal
import java.util.*;

// N 叉树节点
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

class Solution {
    // 层序遍历（BFS）：q 为当前层节点，每层收集 val，再把 children 作为下一层，直到为空。
    public List<List<Integer>> levelOrder(Node root) {
        List<List<Integer>> ret = new ArrayList<>();
        if (root == null) return ret;
        List<Node> q = new ArrayList<>();
        q.add(root);
        while (!q.isEmpty()) {
            List<Integer> level = new ArrayList<>();
            List<Node> next = new ArrayList<>();
            for (Node node : q) {
                level.add(node.val);
                for (Node child : node.children)
                    if (child != null) next.add(child);
            }
            ret.add(level);
            q = next;
        }
        return ret;
    }
}
