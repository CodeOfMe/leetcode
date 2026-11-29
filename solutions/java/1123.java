// 1123. Lowest Common Ancestor of Deepest Leaves
import java.util.*;
class Solution {
    public TreeNode lcaDeepestLeaves(TreeNode root) {
        return helper(root).node;
    }

    // 返回子树的最大深度与最深叶子节点的最近公共祖先
    private Result helper(TreeNode root) {
        if (root == null) {
            return new Result(0, null);
        }
        Result l = helper(root.left);
        Result r = helper(root.right);

        TreeNode node;
        if (l.depth > r.depth) {
            node = l.node;
        } else if (l.depth < r.depth) {
            node = r.node;
        } else {
            // 左右深度相同，当前节点即最深叶子的 LCA
            node = root;
        }
        return new Result(Math.max(l.depth, r.depth) + 1, node);
    }

    private static class Result {
        int depth;
        TreeNode node;
        Result(int depth, TreeNode node) {
            this.depth = depth;
            this.node = node;
        }
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
