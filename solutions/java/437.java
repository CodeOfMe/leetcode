// 437. Path Sum III
import java.util.*;
class TreeNode { int val; TreeNode left, right; TreeNode(int v){val=v;} }
class Solution {
    // 寻找二叉树中和为 target 的路径数量。
    // dic[node] 保存以该节点结尾的所有路径和，递归时把父节点的路径和列表传下来。
    public int pathSum(TreeNode root, int targetSum) {
        int[] res = {0};
        traverse(root, new ArrayList<>(), targetSum, res);
        return res[0];
    }

    private void traverse(TreeNode node, List<Integer> parent, int target, int[] res) {
        if (node == null) return;
        List<Integer> cur = new ArrayList<>();
        cur.add(node.val);
        if (node.val == target) res[0]++;
        for (int p : parent) {
            int v = p + node.val;
            cur.add(v);
            if (v == target) res[0]++;
        }
        traverse(node.left, cur, target, res);
        traverse(node.right, cur, target, res);
    }
}
