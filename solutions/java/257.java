// 257. Binary Tree Paths
import java.util.*;
class Solution {
    // 深度优先搜索，遇到叶子节点就记录一条完整路径
    private void dfs(TreeNode node, List<Integer> arr) {
        if (node.left == null && node.right == null) {
            // 没有左右子节点，记录一条 "a->b->c" 形式的路径
            StringBuilder sb = new StringBuilder();
            for (int i = 0; i < arr.size(); i++) {
                if (i > 0) sb.append("->");
                sb.append(arr.get(i));
            }
            res.add(sb.toString());
        }
        if (node.left != null) {
            arr.add(node.left.val);
            dfs(node.left, arr);
            arr.remove(arr.size() - 1);
        }
        if (node.right != null) {
            arr.add(node.right.val);
            dfs(node.right, arr);
            arr.remove(arr.size() - 1);
        }
    }

    private List<String> res = new ArrayList<>();

    public List<String> binaryTreePaths(TreeNode root) {
        // 如果根节点为空，直接返回空列表
        if (root == null) return res;
        List<Integer> arr = new ArrayList<>();
        arr.add(root.val);
        dfs(root, arr);
        return res;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
