// 623. Add One Row to Tree
import java.util.*;
class Solution {
    public TreeNode addOneRow(TreeNode root, int v, int d) {
        // 初始化队列和深度计数器
        List<TreeNode> q = new ArrayList<>();
        q.add(root);
        int depth = 1;

        // 遍历至目标插入行的父节点所在的层级
        while (depth != d) {
            List<TreeNode> nq = new ArrayList<>();
            for (TreeNode node : q) {
                if (node.left != null) nq.add(node.left);
                if (node.right != null) nq.add(node.right);
            }
            q = nq;
            depth++;
        }

        // 当插入行不在根节点时，创建新节点并连接到原树
        if (d != 1) {
            for (TreeNode node : q) {
                TreeNode oldLeft = node.left;
                TreeNode oldRight = node.right;
                node.left = new TreeNode(v);
                node.right = new TreeNode(v);
                node.left.left = oldLeft;
                node.right.right = oldRight;
            }
            return root;
        }
        // 当插入行为根节点所在的行时，创建新根节点并连接原树
        else {
            TreeNode first = new TreeNode(v);
            first.left = root;
            return first;
        }
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
