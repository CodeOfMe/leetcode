// 538. Convert BST to Greater Tree
import java.util.*;
class TreeNode { int val; TreeNode left; TreeNode right; TreeNode(int x) { val = x; } }
class Solution {
    // 忠实移植 Python：反序中序遍历（右->根->左），累加和 residue 更新节点值。
    int residue;

    void traverse(TreeNode node) {
        if (node == null) return;
        traverse(node.right);
        node.val += residue;
        residue = node.val;
        traverse(node.left);
    }

    public TreeNode convertBST(TreeNode root) {
        residue = 0;
        traverse(root);
        return root;
    }
}
