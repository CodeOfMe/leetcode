// 236. Lowest Common Ancestor of a Binary Tree
import java.util.*;

class Solution {
    // 普通二叉树：DFS 建立父指针表，再走 p 的祖先链求交
    public TreeNode lowestCommonAncestor(TreeNode root, TreeNode p, TreeNode q) {
        Map<TreeNode, TreeNode> parent = new HashMap<>();  // 记录每个节点的父节点
        Deque<TreeNode> stack = new ArrayDeque<>();        // 用栈做深度优先搜索
        parent.put(root, null);
        stack.push(root);
        while (!parent.containsKey(p) || !parent.containsKey(q)) {
            TreeNode node = stack.pop();
            if (node.left != null)  { parent.put(node.left, node);  stack.push(node.left); }
            if (node.right != null) { parent.put(node.right, node); stack.push(node.right); }
        }
        Set<TreeNode> ancestors = new HashSet<>();         // 记录 p 的所有祖先
        while (p != null) { ancestors.add(p); p = parent.get(p); }
        while (!ancestors.contains(q)) q = parent.get(q);  // 沿 q 的父链上溯求交
        return q;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
