// 106. Construct Binary Tree from Inorder and Postorder Traversal
import java.util.*;
class Solution {
    private int postIdx;
    // 后序末尾元素为根，在中序里定位 ind，先右子树 [ind+1,hi)，再左子树 [lo,ind)
    private TreeNode build(int[] postorder, int[] inorder, int lo, int hi) {
        if (lo >= hi) return null;
        int val = postorder[postIdx--];
        int ind = lo;
        while (inorder[ind] != val) ind++;
        TreeNode root = new TreeNode(val);
        root.right = build(postorder, inorder, ind + 1, hi);
        root.left = build(postorder, inorder, lo, ind);
        return root;
    }

    public TreeNode buildTree(int[] inorder, int[] postorder) {
        postIdx = postorder.length - 1;
        return build(postorder, inorder, 0, inorder.length);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
