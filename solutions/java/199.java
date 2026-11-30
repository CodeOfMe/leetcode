// 199. Binary Tree Right Side View
import java.util.*;
class TreeNode { int val; TreeNode left, right; TreeNode(int v){val=v;} }
class Solution {
    // 右视图：逐层 BFS，每层取最后一个非空节点的值
    public List<Integer> rightSideView(TreeNode root) {
        List<Integer> res = new ArrayList<>();
        List<TreeNode> q = new ArrayList<>();
        q.add(root);
        while (anyNonNull(q)) {
            res.add(q.get(q.size() - 1).val); // 当前层最右节点
            List<TreeNode> nq = new ArrayList<>();
            for (TreeNode node : q) {
                if (node == null) continue;
                if (node.left != null) nq.add(node.left);
                if (node.right != null) nq.add(node.right);
            }
            q = nq;
        }
        return res;
    }

    private boolean anyNonNull(List<TreeNode> v) {
        for (TreeNode p : v) if (p != null) return true;
        return false;
    }
}
