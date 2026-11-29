// 112. Path Sum
class Solution {
    // 是否存在根到叶子的路径，其节点值之和等于 targetSum
    public boolean hasPathSum(TreeNode root, int targetSum) {
        if (root == null) return false;      // 根为空返回 false
        targetSum -= root.val;               // 减去当前节点值
        // 到达叶子且剩余为 0，找到符合条件路径
        if (root.left == null && root.right == null && targetSum == 0) return true;
        return hasPathSum(root.left, targetSum) || hasPathSum(root.right, targetSum);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
