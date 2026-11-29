// 543. Diameter of Binary Tree
import java.util.*;
class TreeNode { int val; TreeNode left; TreeNode right; TreeNode(int x) { val = x; } }
class Solution {
    // 忠实移植 Python：DFS 返回向下的最长路径长度，res 记录左右路径之和的最大值。
    int res;

    int traverse(TreeNode node) {
        if (node == null) return 0;
        int left = traverse(node.left);
        int right = traverse(node.right);
        res = Math.max(left + right, res);
        return 1 + Math.max(left, right);
    }

    public int diameterOfBinaryTree(TreeNode root) {
        res = 0;
        traverse(root);
        return res;
    }
}
