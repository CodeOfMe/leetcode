// 700. Search in a Binary Search Tree
import java.util.*;

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}

class Solution {
    // 二叉搜索树查找：目标小往左，大往右，否则返回当前节点
    public TreeNode searchBST(TreeNode root, int val) {
        if (root != null && val < root.val)
            return searchBST(root.left, val);
        else if (root != null && val > root.val)
            return searchBST(root.right, val);
        return root;
    }
}
