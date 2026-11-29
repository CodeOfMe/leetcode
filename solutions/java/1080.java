// 1080. Insufficient Nodes in Root to Leaf Paths
import java.util.*;

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode() {}
    TreeNode(int val) { this.val = val; }
}

class Solution {
    // 检查并修剪树，使得所有从根到叶的路径上的节点值之和至少为给定的限制。
    public TreeNode sufficientSubset(TreeNode root, int limit) {
        if (root.left == null && root.right == null) {
            // 叶子节点：若其值不满足剩余限制则删除
            return root.val < limit ? null : root;
        }
        if (root.left != null)
            // 递归处理左子树，并更新路径和
            root.left = sufficientSubset(root.left, limit - root.val);
        if (root.right != null)
            // 递归处理右子树，并更新路径和
            root.right = sufficientSubset(root.right, limit - root.val);
        // 若左右子节点都被修剪掉，则该节点可被移除
        return (root.left != null || root.right != null) ? root : null;
    }
}
