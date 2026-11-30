// 655. Print Binary Tree
import java.util.*;

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}

class Solution {
    // 计算列数（宽度），Python 里命名为 height
    private int traverse(TreeNode node) {
        if (node == null) return 0;
        return Math.max(traverse(node.left), traverse(node.right)) * 2 + 1;
    }

    // 栈按层推进，节点位置用 padding 折半推导。
    public List<List<String>> printTree(TreeNode root) {
        List<List<String>> res = new ArrayList<>();
        if (root == null) return res;
        int width = traverse(root);
        List<TreeNode> stack = new ArrayList<>();
        Map<TreeNode, Integer> dic = new HashMap<>();
        stack.add(root);
        dic.put(root, width / 2);
        int padding = width / 2;
        while (!stack.isEmpty()) {
            String[] out = new String[width];
            Arrays.fill(out, "");
            List<TreeNode> tmp = new ArrayList<>();
            padding = padding / 2;
            for (TreeNode node : stack) {
                int p = dic.get(node);
                out[p] = String.valueOf(node.val);
                if (node.left != null) { dic.put(node.left, p - padding - 1); tmp.add(node.left); }
                if (node.right != null) { dic.put(node.right, p + padding + 1); tmp.add(node.right); }
            }
            res.add(Arrays.asList(out));
            stack = tmp;
        }
        return res;
    }
}
