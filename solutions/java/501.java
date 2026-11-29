// 501. Mode in Binary Search Tree
import java.util.*;

class TreeNode { int val; TreeNode left, right; TreeNode(int x) { val = x; } }

class Solution {
    List<Integer> keys = new ArrayList<>();
    Map<Integer, Integer> freq = new HashMap<>();

    // 先序遍历统计频次（保持首次出现顺序），再取频次等于最大频次的所有值。
    private void traverse(TreeNode node) {
        if (node == null) return;
        if (!freq.containsKey(node.val)) keys.add(node.val);
        freq.put(node.val, freq.getOrDefault(node.val, 0) + 1);
        traverse(node.left);
        traverse(node.right);
    }

    public int[] findMode(TreeNode root) {
        traverse(root);
        int mx = 0;
        for (int v : freq.values()) mx = Math.max(mx, v);
        List<Integer> res = new ArrayList<>();
        for (int k : keys) if (freq.get(k) == mx) res.add(k);
        int[] out = new int[res.size()];
        for (int i = 0; i < out.length; i++) out[i] = res.get(i);
        return out;
    }
}
