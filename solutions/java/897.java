// 897. Increasing Order Search Tree
import java.util.*;
class TreeNode { int val; TreeNode left; TreeNode right; TreeNode(int x) { val = x; } }
class Solution {
    public TreeNode increasingBST(TreeNode root) { return increasingBST(root, null); }

    // 递归重构为右链单调递增树，tail 为重排后应接的尾
    TreeNode increasingBST(TreeNode root, TreeNode tail) {
        if (root == null) return tail;                     // 空节点返回尾节点
        TreeNode res = increasingBST(root.left, root);     // 先处理左子树
        root.left = null;                                  // 清除左指针保证单调
        root.right = increasingBST(root.right, tail);      // 处理右子树并接上 tail
        return res;
    }
}
