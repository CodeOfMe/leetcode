// 104. Maximum Depth of Binary Tree
class Solution {
    private int depth(TreeNode root, int d) {
        if (root == null) return d;
        return Math.max(depth(root.left, d + 1), depth(root.right, d + 1));
    }

    public int maxDepth(TreeNode root) {
        return depth(root, 0);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
