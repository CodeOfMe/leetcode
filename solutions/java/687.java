// 687. Longest Univalue Path
class Solution {
    private int longest;

    private int traverse(TreeNode node) {
        if (node == null) return 0;
        int leftLen = traverse(node.left);
        int rightLen = traverse(node.right);
        int left = (node.left != null && node.left.val == node.val) ? leftLen + 1 : 0;
        int right = (node.right != null && node.right.val == node.val) ? rightLen + 1 : 0;
        longest = Math.max(longest, left + right);
        return Math.max(left, right);
    }

    public int longestUnivaluePath(TreeNode root) {
        longest = 0;
        traverse(root);
        return longest;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
