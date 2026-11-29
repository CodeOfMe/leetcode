// 113. Path Sum II
import java.util.*;

class Solution {
    List<List<Integer>> res = new ArrayList<>();

    // 先序遍历，residue 为根到父节点的和；path 为当前路径
    private void traverse(TreeNode node, List<Integer> path, int residue, int target) {
        if (node == null) return;
        List<Integer> q = new ArrayList<>(path);
        q.add(node.val);                     // path + [node.val]
        if (node.left == null && node.right == null && residue + node.val == target) {
            res.add(q);                      // 命中，整条路径入结果
            return;
        }
        traverse(node.left, q, residue + node.val, target);
        traverse(node.right, q, residue + node.val, target);
    }

    // 查找所有根到叶子且路径和等于 targetSum 的路径
    public List<List<Integer>> pathSum(TreeNode root, int targetSum) {
        res = new ArrayList<>();
        traverse(root, new ArrayList<>(), 0, targetSum);
        return res;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
