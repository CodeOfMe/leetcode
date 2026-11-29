// 988. Smallest String Starting From Leaf
import java.util.*;

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}

class Solution {
    String res = "";

    void dfs(TreeNode root, String s) {
        s = (char) ('a' + root.val) + s; // 前插当前节点字符
        if (root.left == null && root.right == null) {
            // 到达叶子：取字典序较小者
            if (res.isEmpty() || s.compareTo(res) < 0) res = s;
        } else {
            if (root.left != null) dfs(root.left, s);
            if (root.right != null) dfs(root.right, s);
        }
    }

    public String smallestFromLeaf(TreeNode root) {
        dfs(root, "");
        return res;
    }
}
