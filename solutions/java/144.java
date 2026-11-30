// 144. Binary Tree Preorder Traversal
import java.util.*;
class TreeNode { int val; TreeNode left, right; TreeNode(int v){val=v;} }
class Solution {
    // 忠实移植 Python 的队列法：res 始终维护成先序顺序，q 为当前层待展开节点。
    // 对每个 node，把右孩子插到 res 中 node 之后，再把左孩子插到 node 之后，
    // 于是 res 变成 node, left, right 的先序排列；tmp 收集下一层节点。
    public List<Integer> preorderTraversal(TreeNode root) {
        List<TreeNode> res = new ArrayList<>();
        List<TreeNode> q = new ArrayList<>();
        res.add(root);
        q.add(root);
        while (anyNonNull(q)) {
            List<TreeNode> tmp = new ArrayList<>();
            for (TreeNode node : q) {
                if (node == null) continue;
                if (node.right != null) {
                    res.add(res.indexOf(node) + 1, node.right);
                    tmp.add(node.right); // tmp.append
                }
                if (node.left != null) {
                    res.add(res.indexOf(node) + 1, node.left);
                    // tmp.insert(-1, left)：插到最后一个元素之前；空则等价于追加
                    if (!tmp.isEmpty()) tmp.add(tmp.size() - 1, node.left);
                    else tmp.add(node.left);
                }
            }
            q = tmp;
        }
        List<Integer> out = new ArrayList<>();
        for (TreeNode p : res) if (p != null) out.add(p.val); // 过滤掉 None
        return out;
    }

    private boolean anyNonNull(List<TreeNode> v) {
        for (TreeNode p : v) if (p != null) return true;
        return false;
    }
}
