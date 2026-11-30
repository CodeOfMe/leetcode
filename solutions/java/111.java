// 111. Minimum Depth of Binary Tree
import java.util.*;
class Solution {
    // 递归计算节点子树的最小深度
    public int compute(TreeNode node) {
        if (node == null) return 0; // 空节点深度为 0
        int leftD = compute(node.left);
        int rightD = compute(node.right);
        if (node.left != null && node.right != null) {
            // 左右孩子都不为空时，取较浅的那一个子树深度加 1
            return Math.min(leftD, rightD) + 1;
        }
        // 只有一个子节点或没有子节点时，返回非空子树深度加 1
        return Math.max(leftD, rightD) + 1;
    }

    // 计算二叉树的最小深度
    public int minDepth(TreeNode root) {
        return compute(root);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
