// 1161. Maximum Level Sum of a Binary Tree
import java.util.*;
class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
class Solution {
    // 层序遍历，返回层和最大的层号（同和取最小层号）
    public int maxLevelSum(TreeNode root) {
        if (root == null) return 0;
        int bestSum = Integer.MIN_VALUE, bestLevel = 1, level = 0;
        List<TreeNode> q = new ArrayList<>();
        q.add(root);
        while (!q.isEmpty()) {
            int s = 0;
            List<TreeNode> nxt = new ArrayList<>();
            for (TreeNode node : q) {
                s += node.val;
                if (node.left != null) nxt.add(node.left);
                if (node.right != null) nxt.add(node.right);
            }
            level++;
            if (s > bestSum) { bestSum = s; bestLevel = level; }
            q = nxt;
        }
        return bestLevel;
    }
}
