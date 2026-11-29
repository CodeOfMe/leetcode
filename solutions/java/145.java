// 145. Binary Tree Postorder Traversal
import java.util.*;

class Solution {
    public List<Integer> postorderTraversal(TreeNode root) {
        List<Integer> ret = new ArrayList<>();
        Deque<TreeNode> stack = new ArrayDeque<>();
        if (root != null) {
            stack.push(root);
        }
        while (!stack.isEmpty()) {
            TreeNode node = stack.pop();
            ret.add(node.val);
            // 将右子节点和左子节点依次压入栈中，确保先处理左子树
            if (node.right != null) stack.push(node.right);
            if (node.left != null) stack.push(node.left);
        }
        // 反转列表以获得正确的后序遍历结果
        Collections.reverse(ret);
        return ret;
    }
}

class TreeNode {
    int val;
    TreeNode left, right;
    TreeNode() {}
    TreeNode(int val) { this.val = val; }
}
