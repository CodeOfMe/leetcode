// 1261. Find Elements in a Contaminated Binary Tree
import java.util.*;

class TreeNode {
    int val;
    TreeNode left, right;
    TreeNode(int x) { val = x; }
}

class FindElements {
    Set<Integer> nums = new HashSet<>(); // 还原后的所有节点值

    // 按 contaminated 规则还原：左子 = 2*real+1，右子 = 2*real+2
    private void dfs(TreeNode node, int real) {
        if (node == null) return;
        node.val = real;
        nums.add(real);
        dfs(node.left, real * 2 + 1);
        dfs(node.right, real * 2 + 2);
    }

    public FindElements(TreeNode root) { dfs(root, 0); }

    public boolean find(int target) { return nums.contains(target); }
}
