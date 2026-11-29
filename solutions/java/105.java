// 105. Construct Binary Tree from Preorder and Inorder Traversal
import java.util.*;
class Solution {
    private int preIdx;
    // 先序首元素为根，在中序里定位 ind，左子树 [lo,ind)，右子树 [ind+1,hi)
    private TreeNode build(int[] preorder, int[] inorder, int lo, int hi) {
        if (lo >= hi) return null;
        int val = preorder[preIdx++];
        int ind = lo;
        while (inorder[ind] != val) ind++;
        TreeNode root = new TreeNode(val);
        root.left = build(preorder, inorder, lo, ind);
        root.right = build(preorder, inorder, ind + 1, hi);
        return root;
    }

    public TreeNode buildTree(int[] preorder, int[] inorder) {
        preIdx = 0;
        return build(preorder, inorder, 0, inorder.length);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
