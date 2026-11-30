// 938. Range Sum of BST
import java.util.*;

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode() {}
    TreeNode(int val) { this.val = val; }
    TreeNode(int val, TreeNode left, TreeNode right) {
        this.val = val; this.left = left; this.right = right;
    }
}

class Solution {
    public int rangeSumBST(TreeNode root, int low, int high) {
        // 中序递归：命中范围就累加节点值，否则两边继续
        if (root == null) return 0;
        int l = rangeSumBST(root.left, low, high);
        int r = rangeSumBST(root.right, low, high);
        if (low <= root.val && root.val <= high) return l + r + root.val;
        return l + r;
    }
}
