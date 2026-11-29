// 979. Distribute Coins in Binary Tree
import java.util.*;

class TreeNode { int val; TreeNode left, right; TreeNode(int v){val=v;} }

class Solution {
    // dfs 返回当前子树的硬币盈余（或亏缺），沿途累加 |左| + |右| 即为移动次数
    int dfs(TreeNode node, int[] ans) {
        if (node == null) return 0;
        int L = dfs(node.left, ans), R = dfs(node.right, ans);
        ans[0] += Math.abs(L) + Math.abs(R);
        return node.val + L + R - 1;
    }

    public int distributeCoins(TreeNode root) {
        int[] ans = {0};
        dfs(root, ans);
        return ans[0];
    }
}
