// 637. Average of Levels in Binary Tree
import java.util.*;

class Solution {
    // 广度优先逐层遍历，记录每层平均值
    public List<Double> averageOfLevels(TreeNode root) {
        List<Double> avg = new ArrayList<>();
        List<TreeNode> q = new ArrayList<>();
        if (root != null) q.add(root);
        while (!q.isEmpty()) {
            long sm = 0;
            for (TreeNode node : q) sm += node.val;
            avg.add((double) sm / q.size());
            List<TreeNode> nq = new ArrayList<>();
            for (TreeNode node : q) {
                if (node.left != null) nq.add(node.left);
                if (node.right != null) nq.add(node.right);
            }
            q = nq;
        }
        return avg;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
