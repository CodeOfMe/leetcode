// 98. Validate Binary Search Tree
import java.util.*;
class Solution {
    // 验证节点值是否落在 [mn, mx] 闭区间内，并递归验证左右子树
    private boolean validate(TreeNode node, long mn, long mx) {
        if (node == null) return true;
        if (node.val < mn || node.val > mx) return false;
        return validate(node.left, mn, (long) node.val - 1)
            && validate(node.right, (long) node.val + 1, mx);
    }

    // 检查二叉树是否为有效二叉搜索树（用 long 边界模拟 ±inf，避免 INT_MIN/INT_MAX 节点值误判）
    public boolean isValidBST(TreeNode root) {
        return validate(root, -4294967296L, 4294967296L);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
