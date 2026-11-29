// 654. Maximum Binary Tree
import java.util.*;

class Solution {
    // 区间 [lo,hi) 中取最大值为根，递归构造左右子树
    private TreeNode build(int[] nums, int lo, int hi) {
        if (lo >= hi) return null;
        int pos = lo;
        for (int i = lo; i < hi; i++)
            if (nums[i] > nums[pos]) pos = i;
        TreeNode root = new TreeNode(nums[pos]);
        root.left = build(nums, lo, pos);
        root.right = build(nums, pos + 1, hi);
        return root;
    }

    public TreeNode constructMaximumBinaryTree(int[] nums) {
        return build(nums, 0, nums.length);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
