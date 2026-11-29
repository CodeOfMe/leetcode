// 606. Construct String from Binary Tree
import java.util.*;
class Solution {
    // 将二叉树转换为字符串表示形式。
    // 忠实移植 Python 原解：右子树部分在原代码里带一个字面量 '.'。
    public String tree2str(TreeNode t) {
        if (t == null) return "";

        // 树节点的值
        String parent = String.valueOf(t.val);

        // 左子树部分
        String left = "";
        if (t.left != null || t.right != null)
            left = "(" + tree2str(t.left) + ")";

        // 右子树部分（原 Python 里带一个字面量 '.'）
        String right = "";
        if (t.right != null)
            right = "(." + tree2str(t.right) + ")";

        // 返回完整的字符串表示形式
        return parent + left + right;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
