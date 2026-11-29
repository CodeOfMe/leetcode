// 617. Merge Two Binary Trees
import java.util.*;
class Solution {
    // 合并两棵二叉树，将它们的节点值相加。
    public TreeNode mergeTrees(TreeNode t1, TreeNode t2) {
        if (t1 != null && t2 != null) {
            // 创建新的根节点，值为两棵树根节点值之和
            TreeNode root = new TreeNode(t1.val + t2.val);
            // 递归合并左子树和右子树
            root.left = mergeTrees(t1.left, t2.left);
            root.right = mergeTrees(t1.right, t2.right);
            return root;
        } else {
            // 至少一棵为空，返回非空的那棵（都为空则返回 null）
            return t1 != null ? t1 : t2;
        }
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
