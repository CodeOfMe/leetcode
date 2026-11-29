// 958. Check Completeness of a Binary Tree
import java.util.*;
class Solution {
    public boolean isCompleteTree(TreeNode root) {
        // 层序遍历，遇到空节点后不应再出现非空节点
        Queue<TreeNode> q = new LinkedList<>();
        q.add(root);
        boolean seenNull = false;
        while (!q.isEmpty()) {
            TreeNode node = q.poll();
            if (node == null) { seenNull = true; continue; }
            if (seenNull) return false; // 空节点之后仍有非空节点
            q.add(node.left);
            q.add(node.right);
        }
        return true;
    }
}
class TreeNode {
    int val; TreeNode left; TreeNode right;
    TreeNode(int x) { val = x; }
}
