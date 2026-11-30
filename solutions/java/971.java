// 971. Flip Binary Tree To Match Preorder Traversal
import java.util.*;
class TreeNode { int val; TreeNode left; TreeNode right; }
class Solution {
    List<Integer> res = new ArrayList<>();
    int idx = 0;
    boolean dfs(TreeNode node, List<Integer> voyage) {
        if (node == null) return true;
        if (idx >= voyage.size() || node.val != voyage.get(idx)) return false;
        idx++;
        if (node.left != null && (idx >= voyage.size() || node.left.val != voyage.get(idx))) {
            TreeNode t = node.left; node.left = node.right; node.right = t;
            res.add(node.val);
        }
        return dfs(node.left, voyage) && dfs(node.right, voyage);
    }
    public List<Integer> flipMatchVoyage(TreeNode root, List<Integer> voyage) {
        res.clear();
        idx = 0;
        if (dfs(root, voyage)) return res;
        return Arrays.asList(-1);
    }
}
