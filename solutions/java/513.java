// 513. Find Bottom Left Tree Value
import java.util.*;
class Solution {
    // 逐层 BFS：每层第一个节点的值即该层最左值，最后一层的最左值即答案。
    public int findBottomLeftValue(TreeNode root) {
        List<TreeNode> bfs = new ArrayList<>();
        bfs.add(root);
        int left = root.val;
        while (!bfs.isEmpty()) {
            left = bfs.get(0).val;   // 当前层最左节点的值
            List<TreeNode> next = new ArrayList<>();
            for (TreeNode node : bfs) {
                if (node.left != null) next.add(node.left);
                if (node.right != null) next.add(node.right);
            }
            bfs = next;
        }
        return left;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
