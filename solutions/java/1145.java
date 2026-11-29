// 1145. Binary Tree Coloring Game
import java.util.*;

class TreeNode {
    int val;
    TreeNode left, right;
    TreeNode(int x) { val = x; }
}

class Solution {
    int[] c = new int[2]; // 目标节点 x 的左右子树节点数
    int x;

    // 递归统计每个子树节点数，找到值为 x 的节点记录其左右子树大小
    int count(TreeNode node) {
        if (node == null) return 0;
        int l = count(node.left), r = count(node.right);
        if (node.val == x) { c[0] = l; c[1] = r; }
        return l + r + 1;
    }

    public boolean btreeGameWinningMove(TreeNode root, int n, int x) {
        this.x = x; c[0] = c[1] = 0;
        int totalNodes = count(root);
        // 剩余部分（非 x 所在子树）= total - c[0] - c[1] - 1
        int rest = totalNodes - c[0] - c[1] - 1;
        return totalNodes / 2 < Math.max(Math.max(c[0], c[1]), rest);
    }
}
