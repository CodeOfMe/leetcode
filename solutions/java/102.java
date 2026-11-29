// 102. Binary Tree Level Order Traversal
import java.util.*;
class Solution {
    // 广度优先逐层遍历：q 为当前层节点，每层收集值后展开成下一层
    public List<List<Integer>> levelOrder(TreeNode root) {
        List<List<Integer>> res = new ArrayList<>();
        List<TreeNode> q = new ArrayList<>();
        if (root != null) q.add(root);
        while (!q.isEmpty()) {
            List<Integer> vals = new ArrayList<>();
            for (TreeNode node : q) vals.add(node.val);
            res.add(vals);
            List<TreeNode> nq = new ArrayList<>();
            for (TreeNode node : q) {
                if (node.left != null) nq.add(node.left);
                if (node.right != null) nq.add(node.right);
            }
            q = nq;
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
