// 979. Distribute Coins in Binary Tree
import java.util.*;

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}

class Solution {
    int ans;

    // DFS 返回当前子树需要向外送出（或需要补足）的硬币数
    int dfs(TreeNode node) {
        if (node == null) return 0;
        int L = dfs(node.left), R = dfs(node.right);
        ans += Math.abs(L) + Math.abs(R);
        return node.val + L + R - 1;
    }

    public int distributeCoins(TreeNode root) {
        ans = 0;
        dfs(root);
        return ans;
    }
}
