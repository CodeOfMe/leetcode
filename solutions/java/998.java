// 998. Maximum Binary Tree II
import java.util.*;
class TreeNode { int val; TreeNode left; TreeNode right; TreeNode(int v) { val = v; } }
class Solution {
    // 沿右子树下降：若新值更大或到达空位，把原节点作为新节点左孩子挂上，
    // 通过 parent 修正父节点指针。
    TreeNode helper(TreeNode root, int val, TreeNode parent) {
        if (root == null || val > root.val) {
            TreeNode node = new TreeNode(val);
            node.left = root;
            if (parent != null) {
                if (parent.right == root) parent.right = node;
                else parent.left = node;
            }
            return node;
        } else {
            root.right = helper(root.right, val, root);
        }
        return root;
    }
    public TreeNode insertIntoMaxTree(TreeNode root, int val) {
        return helper(root, val, null);
    }
}
