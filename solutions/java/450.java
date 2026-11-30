// 450. Delete Node in a BST
import java.util.*;
class TreeNode { int val; TreeNode left; TreeNode right; TreeNode(int v){ val = v; } }
class Solution {
    // 二叉搜索树删除：命中后用右子树最小值替换并递归删除该最小节点
    public TreeNode deleteNode(TreeNode root, int key) {
        if (root == null) return null;
        if (root.val > key) {
            root.left = deleteNode(root.left, key);   // key 在左子树
        } else if (root.val < key) {
            root.right = deleteNode(root.right, key); // key 在右子树
        } else {
            if (root.right == null) return root.left;
            else if (root.left == null) return root.right;
            else {
                TreeNode tmp = root.right;
                int mini = tmp.val;
                while (tmp.left != null) { tmp = tmp.left; mini = tmp.val; }
                root.val = mini;
                root.right = deleteNode(root.right, mini);
            }
        }
        return root;
    }
}
