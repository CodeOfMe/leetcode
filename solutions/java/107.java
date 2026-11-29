// 107. Binary Tree Level Order Traversal II
import java.util.*;
class Solution {
    // 广度优先逐层收集每层节点值，最后逆序返回（从底到顶）
    public List<List<Integer>> levelOrderBottom(TreeNode root) {
        List<List<Integer>> levels = new ArrayList<>();
        List<TreeNode> q = new ArrayList<>();
        if (root != null) q.add(root);
        while (!q.isEmpty()) {
            List<Integer> vals = new ArrayList<>();
            for (TreeNode node : q) vals.add(node.val);
            levels.add(vals);
            List<TreeNode> nq = new ArrayList<>();
            for (TreeNode node : q) {
                if (node.left != null) nq.add(node.left);
                if (node.right != null) nq.add(node.right);
            }
            q = nq;
        }
        Collections.reverse(levels);
        return levels;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
