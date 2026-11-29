// 129. Sum Root to Leaf Numbers
class Solution {
    private int res = 0;

    // DFS 累加路径数值：每下一层 cur*10+node.val，叶子处计入 res
    private void traverse(TreeNode node, int cur) {
        if (node == null) return;
        cur = cur * 10 + node.val;
        if (node.left == null && node.right == null) {
            res += cur;                      // 叶子：把路径数值加入结果
            return;
        }
        traverse(node.left, cur);
        traverse(node.right, cur);
    }

    // 计算根到各叶子所组成数字之和
    public int sumNumbers(TreeNode root) {
        res = 0;
        traverse(root, 0);
        return res;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
