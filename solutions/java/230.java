// 230. Kth Smallest Element in a BST
class Solution {
    int k;
    Integer res;

    // 中序遍历，计数器计到第 k 个时记录结果
    public int kthSmallest(TreeNode root, int k) {
        this.k = 0;
        this.res = null;
        dfs(root, k);
        return res;
    }

    private void dfs(TreeNode root, int k) {
        if (root == null) return;
        if (this.k < k && root.left != null) dfs(root.left, k);
        this.k++;
        if (this.k == k) res = root.val;
        if (this.k < k && root.right != null) dfs(root.right, k);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
