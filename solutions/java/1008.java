// 1008. Construct Binary Search Tree from Preorder Traversal
class Solution {
    // 用栈维护当前父节点链，O(n) 先序构建 BST
    public TreeNode bstFromPreorder(int[] preorder) {
        TreeNode root = new TreeNode(preorder[0]);
        java.util.Deque<TreeNode> stack = new java.util.ArrayDeque<>();
        stack.push(root);
        for (int i = 1; i < preorder.length; i++) {
            int value = preorder[i];
            TreeNode node = new TreeNode(value);
            if (value < stack.peek().val) {
                stack.peek().left = node;
                stack.push(node);
            } else {
                TreeNode last = null;
                while (!stack.isEmpty() && stack.peek().val < value) {
                    last = stack.pop();
                }
                last.right = node;
                stack.push(node);
            }
        }
        return root;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
