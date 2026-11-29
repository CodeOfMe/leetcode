// 1022. Sum of Root To Leaf Binary Numbers
class Solution {
    // 递归：num=(num<<1)+val 累加路径二进制值；叶子返回该值，内部节点返回左右子之和，逐层 mod 1e9+7。
    private long dfs(TreeNode r, long num) {
        if (r == null) return 0;
        num = (num << 1) + r.val;
        long res;
        if (r.left != null || r.right != null) {
            res = dfs(r.left, num) + dfs(r.right, num);
        } else {
            res = num;
        }
        return res % 1000000007L;
    }

    public int sumRootToLeaf(TreeNode r) {
        return (int) dfs(r, 0);
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
