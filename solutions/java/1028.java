// 1028. Recover a Tree From Preorder Traversal
import java.util.*;

class TreeNode {
    int val;
    TreeNode left, right;
    TreeNode(int x) { val = x; }
}

class Solution {
    // 解析前序字符串：每个节点前导 '-' 的个数即其深度。用 stack[d] 记录深度 d 的节点，
    // 新节点挂到 stack[d-1] 的 left（空）或 right（非空）。
    public TreeNode recoverFromPreorder(String S) {
        int n = S.length();
        TreeNode[] stack = new TreeNode[n + 1];
        TreeNode root = null;
        int i = 0;
        while (i < n) {
            int depth = 0;
            while (i < n && S.charAt(i) == '-') { depth++; i++; }
            int val = 0;
            while (i < n && Character.isDigit(S.charAt(i))) { val = val * 10 + (S.charAt(i) - '0'); i++; }
            TreeNode node = new TreeNode(val);
            if (depth == 0) {
                root = node;
            } else {
                TreeNode parent = stack[depth - 1];
                if (parent.left == null) parent.left = node;
                else parent.right = node;
            }
            stack[depth] = node;
        }
        return root;
    }
}
