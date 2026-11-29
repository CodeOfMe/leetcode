// 919. Complete Binary Tree Inserter
import java.util.*;
class TreeNode { int val; TreeNode left, right; TreeNode(int v){val=v;} }

class CBTInserter {
    List<TreeNode> arr = new ArrayList<>();   // 层序数组，下标 i 的孩子在 2i+1 / 2i+2

    public CBTInserter(TreeNode root) {
        // 广度优先收集已有节点，构建自底向上的完全二叉树表示
        Deque<TreeNode> q = new ArrayDeque<>(); q.add(root);
        while (!q.isEmpty()) {
            TreeNode node = q.poll();
            arr.add(node);
            if (node.left != null) q.add(node.left);
            if (node.right != null) q.add(node.right);
        }
    }

    // 插入节点，返回插入节点的父节点值
    public int insert(int v) {
        TreeNode parent = arr.get((arr.size() - 1) / 2);
        TreeNode child = new TreeNode(v);
        if (arr.size() % 2 == 0) parent.right = child;   // 偶数填右孩子
        else parent.left = child;                        // 否则填左孩子
        arr.add(child);
        return parent.val;
    }

    public TreeNode get_root() { return arr.get(0); }
}
