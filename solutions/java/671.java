// 671. Second Minimum Node In a Binary Tree
class Solution {
    private int rootVal;
    private int sec;

    // 深度优先搜索，更新严格大于根值的第二小值
    private void dfs(TreeNode node) {
        if (node == null) return;
        dfs(node.left);
        dfs(node.right);
        if (rootVal < node.val && node.val < sec) {
            sec = node.val;
        }
    }

    public int findSecondMinimumValue(TreeNode root) {
        sec = Integer.MAX_VALUE;
        if (root != null) {
            rootVal = root.val;
            dfs(root);
        }
        return sec < Integer.MAX_VALUE ? sec : -1;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
