// 894. All Possible Full Binary Trees
import java.util.*;
class TreeNode { int val; TreeNode left; TreeNode right; TreeNode(int x) { val = x; } }
class Solution {
    // 生成结点数为 n 的所有满二叉树
    List<TreeNode> constr(int n) {
        List<TreeNode> res = new ArrayList<>();
        if (n == 1) { res.add(new TreeNode(0)); return res; }   // 单叶
        for (int i = 1; i < n; i += 2) {            // 左子树 i 个，右子树 n-i-1 个
            List<TreeNode> ls = constr(i);
            List<TreeNode> rs = constr(n - i - 1);
            for (TreeNode l : ls)
                for (TreeNode r : rs) {
                    TreeNode m = new TreeNode(0);
                    m.left = l; m.right = r;        // 各树共享子节点引用
                    res.add(m);
                }
        }
        return res;
    }

    public List<TreeNode> allPossibleFBT(int N) { return constr(N); }
}
