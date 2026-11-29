// 783. Minimum Distance Between BST Nodes
import java.util.*;
class TreeNode { int val; TreeNode left; TreeNode right; }
class Solution {
    // 深度优先搜索：空节点返回 (inf, inf, -inf) 表示不存在差值与边界
    // 返回三元组：子树内最小差值、子树最小值、子树最大值
    private double[] dfs(TreeNode node) {
        if (node == null) return new double[]{Double.POSITIVE_INFINITY, Double.POSITIVE_INFINITY, Double.NEGATIVE_INFINITY};

        double[] l = dfs(node.left);
        double[] r = dfs(node.right);

        // 当前节点与左子树最大值的差、与右子树最小值的差，连同左右子树内部最小差
        double best = Math.min(Math.min(l[0], node.val - l[2]), Math.min(r[0], r[1] - node.val));
        double mn = Math.min(l[1], node.val);
        double mx = Math.max(r[2], node.val);
        return new double[]{best, mn, mx};
    }

    // 二叉查找树中任意两节点间的最小差值
    public double minDiffInBST(TreeNode root) {
        return dfs(root)[0];
    }
}
