// 559. Maximum Depth of N-ary Tree
import java.util.*;
class Solution {
    // 递归求最大深度：叶子返回 1，否则 1 + 各子树最大深度
    public int maxDepth(Node root) {
        if (root == null) return 0;
        int best = 1; // 当前层至少贡献 1
        for (Node c : root.children) best = Math.max(best, 1 + maxDepth(c));
        return best;
    }
}

// N 叉树节点
class Node {
    public int val;
    public List<Node> children;

    public Node() {}
    public Node(int _val) { val = _val; }
    public Node(int _val, List<Node> _children) { val = _val; children = _children; }
}
