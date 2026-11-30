// 404. Sum of Left Leaves
class Solution {
    private int sm;

    // 递归函数，用于遍历节点并累加左叶子节点值
    private void left(TreeNode node) {
        if (node == null) return;
        // 递归处理左子树
        left(node.left);
        // 检查当前节点的左子节点是否为叶节点
        if (node.left != null && node.left.left == null && node.left.right == null) {
            sm += node.left.val;
        }
        // 递归处理右子树
        left(node.right);
    }

    // 计算二叉树中所有左叶子节点的和
    public int sumOfLeftLeaves(TreeNode root) {
        sm = 0;
        left(root);
        return sm;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
