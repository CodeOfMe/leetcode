// 515. Find Largest Value in Each Tree Row
import java.util.*;
class Solution {
    // 给定二叉树根节点，返回每一层中的最大值。逐层 BFS，每层取节点值的最大值。
    public List<Integer> largestValues(TreeNode root) {
        List<Integer> res = new ArrayList<>();
        List<TreeNode> q = new ArrayList<>();
        if (root != null) q.add(root);
        while (!q.isEmpty()) {
            int mx = q.get(0).val;
            for (TreeNode node : q) mx = Math.max(mx, node.val); // 当前层最大值
            res.add(mx);
            List<TreeNode> next = new ArrayList<>();
            for (TreeNode node : q) {
                if (node.left != null) next.add(node.left);
                if (node.right != null) next.add(node.right);
            }
            q = next;
        }
        return res;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
