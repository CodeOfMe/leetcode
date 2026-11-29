// 1038. Binary Search Tree to Greater Sum Tree
import java.util.*;

class TreeNode {
    int val;
    TreeNode left, right;
    TreeNode(int x) { val = x; }
}

class Solution {
    // 类成员累加值
    int val = 0;

    // 反的中序遍历，原地转换成累加树
    public TreeNode bstToGst(TreeNode root) {
        if (root.right != null) bstToGst(root.right);
        root.val = (val = val + root.val);
        if (root.left != null) bstToGst(root.left);
        return root;
    }
}
