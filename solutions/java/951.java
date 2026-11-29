// 951. Flip Equivalent Binary Trees
import java.util.*;
class Solution {
    public boolean flipEquiv(TreeNode root1, TreeNode root2) {
        if (root1 == null || root2 == null) return root1 == root2; // 同时为空才等价
        // 左子节点不匹配（值不同或一方缺失）时翻转 root1 的左右子树
        if ((root1.left != null && root2.left != null && root1.left.val != root2.left.val)
                || (root1.left == null && root2.left != null)
                || (root1.left != null && root2.left == null)) {
            TreeNode t = root1.left; root1.left = root1.right; root1.right = t;
        }
        return root1.val == root2.val
                && flipEquiv(root1.left, root2.left)
                && flipEquiv(root1.right, root2.right);
    }
}
class TreeNode {
    int val; TreeNode left; TreeNode right;
    TreeNode(int x) { val = x; }
}
