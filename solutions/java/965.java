// 965. 单值二叉树 (Univalued Binary Tree)
class Solution {
    // 检查是否为单值二叉树
    public boolean isUnivalTree(TreeNode root) {
        // 如果根节点为空，返回 true
        if (root == null) return true;
        // 检查左、右子节点值是否等于根节点值
        if (root.left != null && root.left.val != root.val) return false;
        if (root.right != null && root.right.val != root.val) return false;
        // 递归检查左、右子树
        return isUnivalTree(root.left) && isUnivalTree(root.right);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
