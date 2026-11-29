// 653. Two Sum IV - Input is a BST
import java.util.*;

class Solution {
    private Set<Integer> dic = new HashSet<>();  // 记录已访问的节点值

    private boolean traverse(TreeNode node, int k) {
        if (node == null) return false;
        int diff = k - node.val;
        if (dic.contains(diff)) return true;
        dic.add(node.val);
        return traverse(node.left, k) || traverse(node.right, k);
    }

    public boolean findTarget(TreeNode root, int k) {
        dic.clear();
        return traverse(root, k);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
