// 572. Subtree of Another Tree
class Solution {
    // 判断 t 是否为 s 的子树：序列化成字符串后判断子串包含关系
    public boolean isSubtree(TreeNode s, TreeNode t) {
        return traverse(s).contains(traverse(t));
    }

    // 递归生成表示当前树结构的字符串，空节点用 "^" 表示
    private String traverse(TreeNode node) {
        if (node == null) return "^";
        return "$" + node.val + "?" + traverse(node.left) + "@" + traverse(node.right);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
