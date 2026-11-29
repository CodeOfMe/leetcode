// 110. Balanced Binary Tree
class Solution {
    // 计算节点高度，返回 -1 表示子树不平衡
    private int computeHeight(TreeNode node) {
        if (node == null) return 0;          // 空节点高度为 0
        int leftH = computeHeight(node.left);
        int rightH = computeHeight(node.right);
        // 任一子树不平衡或左右高度差大于 1，返回 -1
        if (leftH == -1 || rightH == -1 || Math.abs(leftH - rightH) > 1) return -1;
        return Math.max(leftH, rightH) + 1;
    }

    // 高度结果不为 -1 即平衡
    public boolean isBalanced(TreeNode root) {
        return computeHeight(root) != -1;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
