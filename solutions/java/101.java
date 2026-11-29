// 101. Symmetric Tree
class Solution {
    // 检查两棵子树是否互为镜像
    private boolean isMirror(TreeNode left, TreeNode right) {
        if (left == null && right == null) return true;
        if (left == null || right == null) return false;
        if (left.val == right.val) {
            return isMirror(left.left, right.right) && isMirror(left.right, right.left);
        }
        return false;
    }

    public boolean isSymmetric(TreeNode root) {
        if (root == null) return true;   // 空树是对称的
        return isMirror(root.left, root.right);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
