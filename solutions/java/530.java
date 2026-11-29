// 530. Minimum Absolute Difference in BST
import java.util.*;
class TreeNode { int val; TreeNode left; TreeNode right; TreeNode(int x) { val = x; } }
class Solution {
    // 忠实移植 Python：dfs 返回子树 (最小值, 最大值)，空树返回 (+inf, -inf)，res 记录最小差。
    // 空子树哨兵参与差值时用 long 防溢出。
    long res;

    int[] dfs(TreeNode node) {
        if (node == null) return new int[]{Integer.MAX_VALUE, Integer.MIN_VALUE};
        int[] l = dfs(node.left);
        int[] r = dfs(node.right);
        int lMn = l[0], lMx = l[1], rMn = r[0], rMx = r[1];
        long a = (long)node.val - lMx;
        long b = (long)rMn - node.val;
        if (a < res) res = a;
        if (b < res) res = b;
        int mn = Math.min(node.val, lMn);
        int mx = Math.max(node.val, rMx);
        return new int[]{mn, mx};
    }

    public int getMinimumDifference(TreeNode root) {
        res = Integer.MAX_VALUE;
        dfs(root);
        return (int)res;
    }
}
