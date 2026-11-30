// 993. Cousins in Binary Tree
import java.util.*;
class TreeNode { int val; TreeNode left; TreeNode right; }
class Solution {
    int[] res = new int[2]; // [depth, found]
    TreeNode outParent;
    // DFS 找出目标节点的深度与父节点。
    boolean dfs(TreeNode node, TreeNode parent, int depth, int target) {
        if (node == null) return false;
        if (node.val == target) { res[0] = depth; outParent = parent; return true; }
        if (dfs(node.left, node, depth + 1, target)) return true;
        return dfs(node.right, node, depth + 1, target);
    }
    public boolean isCousins(TreeNode root, int x, int y) {
        dfs(root, null, 0, x);
        int dx = res[0];
        TreeNode px = outParent;
        dfs(root, null, 0, y);
        int dy = res[0];
        TreeNode py = outParent;
        return dx == dy && px != py;
    }
}
