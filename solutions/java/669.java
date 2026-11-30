// 669. Trim a Binary Search Tree
class Solution {
    // 修剪二叉搜索树，使所有节点的值位于 [L, R] 之间
    public TreeNode trimBST(TreeNode root, int L, int R) {
        if (root == null) return null;

        // 递归处理左子树和右子树
        root.left = trimBST(root.left, L, R);
        root.right = trimBST(root.right, L, R);

        // 如果当前节点值不在 [L, R] 范围内，返回其符合条件的子节点
        if (root.val > R || root.val < L) {
            return root.left != null ? root.left : root.right;
        }
        return root;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
