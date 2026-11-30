// 99. Recover Binary Search Tree
import java.util.*;
class Solution {
    private TreeNode swap1, swap2, smaller;

    // 中序遍历，找到被交换的两个节点
    private void inorder(TreeNode node) {
        if (node == null) return;
        inorder(node.left);

        // 中序序列里出现逆序对：前一个节点值大于当前节点值
        if (smaller != null && smaller.val > node.val) {
            if (swap1 == null) swap1 = smaller; // 第一个错误节点取首个逆序对前者
            swap2 = node;                       // 第二个错误节点取最后逆序对后者
        }
        smaller = node;

        inorder(node.right);
    }

    // 修复 BST 中被交换的两个节点（原地交换值恢复正确排序）
    public void recoverTree(TreeNode root) {
        inorder(root);
        if (swap1 != null) {
            int tmp = swap1.val;
            swap1.val = swap2.val;
            swap2.val = tmp;
        }
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
