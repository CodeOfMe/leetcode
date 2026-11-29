// 563. Binary Tree Tilt
import java.util.*;
class Solution {
    private int tilt;

    // 后序遍历：traverse 返回以 node 为根的子树节点值之和，
    // 同时把左右子树和之差的绝对值累加到 tilt
    private int traverse(TreeNode node) {
        if (node == null) return 0;
        int left = traverse(node.left);   // 左子树值之和
        int right = traverse(node.right); // 右子树值之和
        tilt += Math.abs(right - left);   // 累加当前节点倾斜度
        return node.val + left + right;   // 当前子树值之和
    }

    public int findTilt(TreeNode root) {
        tilt = 0;
        traverse(root);
        return tilt; // 所有倾斜度之和
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
