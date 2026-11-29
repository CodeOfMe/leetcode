// 508. Find Most Frequent Subtree Sum
import java.util.*;
class Solution {
    // 后序遍历计算每个子树和，用 map 统计频率，返回频率最高的所有子树和
    Map<Integer, Integer> dic = new HashMap<>();
    int mx = 0;

    private int traverse(TreeNode node) {
        if (node == null) return 0;
        int sm = traverse(node.left) + traverse(node.right) + node.val;
        int f = dic.getOrDefault(sm, 0) + 1;
        dic.put(sm, f);
        mx = Math.max(mx, f);
        return sm;
    }

    public List<Integer> findFrequentTreeSum(TreeNode root) {
        List<Integer> res = new ArrayList<>();
        if (root == null) return res;
        traverse(root);
        for (Map.Entry<Integer, Integer> e : dic.entrySet())
            if (e.getValue() == mx) res.add(e.getKey());
        return res;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
