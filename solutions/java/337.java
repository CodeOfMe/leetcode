// 337. House Robber III
import java.util.*;
class TreeNode { int val; TreeNode left, right; TreeNode(int v){val=v;} }

class Solution {
    // 给定一棵二叉树，实现打家劫舍：不能同时偷两个相邻节点。
    // dfs 返回 int[]{不偷当前节点的最大值, 偷当前节点的收益}
    private int[] dfs(TreeNode node) {
        if (node == null) return new int[]{0, 0};  // 空节点返回两个 0
        int[] l = dfs(node.left);   // 递归处理左子树
        int[] r = dfs(node.right);  // 递归处理右子树

        int noSteal = Math.max(l[0], l[1]) + Math.max(r[0], r[1]); // 不偷当前节点
        int steal = node.val + l[0] + r[0];  // 偷当前节点
        return new int[]{noSteal, steal};
    }

    public int rob(TreeNode root) {
        int[] res = dfs(root);
        return Math.max(res[0], res[1]);
    }
}
