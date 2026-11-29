// 1110. Delete Nodes And Return Forest
import java.util.*;
class Solution {
    private List<TreeNode> res;
    private Set<Integer> blacklist;

    public List<TreeNode> delNodes(TreeNode root, int[] to_delete) {
        res = new ArrayList<>();
        blacklist = new HashSet<>();
        for (int x : to_delete) blacklist.add(x);
        dfs(root, null);
        // 根节点没有被删除才加入结果
        if (root != null && !blacklist.contains(root.val)) {
            res.add(root);
        }
        return res;
    }

    // 返回当前节点是否被保留
    private boolean dfs(TreeNode node, TreeNode parent) {
        if (node == null) return true;

        dfs(node.left, node);
        dfs(node.right, node);

        if (blacklist.contains(node.val)) {
            if (parent != null) {
                if (parent.left == node) parent.left = null;
                else parent.right = null;
            }
            // 子节点各自成为新森林的根
            if (node.left != null) res.add(node.left);
            if (node.right != null) res.add(node.right);
            return false;
        }
        return true;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
