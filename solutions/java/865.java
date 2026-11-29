// 865. Smallest Subtree with all the Deepest Nodes
import java.util.*;
class TreeNode { int val; TreeNode left, right; TreeNode(int v){val=v;} }

class Solution {
    private int l = 0;                      // 最大深度
    private Set<Integer> nodes = new HashSet<>(); // 最深叶子节点值集合
    private TreeNode res = null;

    // 第一次 DFS：记录最大深度及该深度上所有节点值
    private void dfs(TreeNode node, int depth) {
        if (node != null) {
            if (depth > l) {
                nodes = new HashSet<>();
                nodes.add(node.val);
                l = depth;
            } else if (depth == l) {
                nodes.add(node.val);
            }
            dfs(node.left, depth + 1);
            dfs(node.right, depth + 1);
        }
    }

    // 第二次 DFS：返回子树里的值集合；覆盖全部最深值时记录答案并清空
    private Set<Integer> dfs2(TreeNode node) {
        if (node == null) return new HashSet<>();
        Set<Integer> total = dfs2(node.left);
        total.addAll(dfs2(node.right));
        total.add(node.val);
        if (total.containsAll(nodes)) {
            res = node; // 包含全部最深叶子的最小子树根
            return new HashSet<>();
        }
        return total;
    }

    public TreeNode subtreeWithAllDeepest(TreeNode root) {
        dfs(root, 0);
        dfs2(root);
        return res;
    }
}
