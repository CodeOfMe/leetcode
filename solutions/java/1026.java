// 1026. Maximum Difference Between Node and Ancestor
import java.util.*;

class TreeNode {
    int val;
    TreeNode left, right;
    TreeNode(int x) { val = x; }
}

class Solution {
    int res = 0;

    // 返回以 node 为根子树的 {最小值, 最大值}，沿途用祖先差更新 res
    private int[] dfs(TreeNode node) {
        int mx = node.val, mn = node.val;

        if (node.left != null) {
            int[] lr = dfs(node.left);
            int lMn = lr[0], lMx = lr[1];
            mx = Math.max(mx, lMx);
            mn = Math.min(mn, lMn);
            res = Math.max(res, Math.abs(lMn - node.val));
            res = Math.max(res, Math.abs(lMx - node.val));
        }

        if (node.right != null) {
            int[] rr = dfs(node.right);
            int rMn = rr[0], rMx = rr[1];
            mx = Math.max(mx, rMx);
            mn = Math.min(mn, rMn);
            res = Math.max(res, Math.abs(rMn - node.val));
            res = Math.max(res, Math.abs(rMx - node.val));
        }

        return new int[]{mn, mx};
    }

    // 计算二叉树中任意两个节点值之间的最大差值，其中较大节点是较小节点的祖先
    public int maxAncestorDiff(TreeNode root) {
        res = 0;
        dfs(root);
        return res;
    }
}
