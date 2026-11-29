// 872. Leaf-Similar Trees
import java.util.*;
class TreeNode { int val; TreeNode left, right; TreeNode(int v){val=v;} }

class Solution {
    // dfs 收集叶子节点值（按从左到右顺序）
    private void dfs(TreeNode node, List<Integer> arr) {
        if (node != null) {
            if (node.left == null && node.right == null) arr.add(node.val); // 叶子节点
            dfs(node.left, arr);
            dfs(node.right, arr);
        }
    }

    // 判断两棵树的叶子序列是否相同
    public boolean leafSimilar(TreeNode root1, TreeNode root2) {
        List<Integer> a1 = new ArrayList<>(), a2 = new ArrayList<>();
        dfs(root1, a1);
        dfs(root2, a2);
        return a1.equals(a2);
    }
}
