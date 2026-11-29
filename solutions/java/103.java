// 103. Binary Tree Zigzag Level Order Traversal
import java.util.*;
class Solution {
    // 逐层遍历，偶数层正序、奇数层倒序加入结果
    public List<List<Integer>> zigzagLevelOrder(TreeNode root) {
        List<List<Integer>> res = new ArrayList<>();
        List<TreeNode> q = new ArrayList<>();
        if (root != null) q.add(root);
        int i = 0;   // 层号
        while (!q.isEmpty()) {
            List<Integer> vals = new ArrayList<>();
            if (i % 2 == 0) {
                for (TreeNode node : q) vals.add(node.val);
            } else {
                for (int k = q.size() - 1; k >= 0; k--) vals.add(q.get(k).val);
            }
            res.add(vals);
            List<TreeNode> nq = new ArrayList<>();
            for (TreeNode node : q) {
                if (node.left != null) nq.add(node.left);
                if (node.right != null) nq.add(node.right);
            }
            q = nq;
            i++;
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
