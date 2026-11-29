// 114. Flatten Binary Tree to Linked List
class Solution {
    // 后序递归：把左子树移到右链，返回调整后该子树最右节点
    private TreeNode traverse(TreeNode node) {
        if (node == null) return null;
        TreeNode left = traverse(node.left);
        TreeNode right = traverse(node.right);
        if (node.left != null) {             // 左子树移到右子树位置，断开左链
            node.right = node.left;
            node.left = null;
        }
        if (right != null) return right;
        if (left != null) return left;
        return node;
    }

    public void flatten(TreeNode root) {
        traverse(root);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
