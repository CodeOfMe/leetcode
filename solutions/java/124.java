// 124. Binary Tree Maximum Path Sum
import java.util.*;

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}

class Solution {
    // res 记录全局最大路径和；dfs 返回以当前节点为端点向下的最大单边路径和
    long dfs(TreeNode node, long[] res) {
        if (node == null) return Long.MIN_VALUE / 4;
        long neg = Long.MIN_VALUE / 4;
        long l = dfs(node.left, res), r = dfs(node.right, res);
        // 以当前节点为端点的最大单边路径和
        long mx = node.val;
        if (l != neg) mx = Math.max(mx, l + node.val);
        if (r != neg) mx = Math.max(mx, r + node.val);
        // 更新全局最大路径和（可含双边）
        long cand = mx;
        long both = node.val;
        if (l != neg) both += l;
        if (r != neg) both += r;
        cand = Math.max(cand, both);
        res[0] = Math.max(res[0], cand);
        return mx;
    }

    public int maxPathSum(TreeNode root) {
        long[] res = {Long.MIN_VALUE / 4};
        dfs(root, res);
        return (int) res[0];
    }
}
