// 662. Maximum Width of Binary Tree
class Solution {
    // 广度优先逐层遍历，按堆下标给节点编号（左=2*i-1，右=2*i）。
    // 每层宽度 = 最右编号 - 最左编号 + 1，取最大。
    public int widthOfBinaryTree(TreeNode root) {
        if (root == null) return 0;
        java.util.Deque<java.util.AbstractMap.SimpleEntry<TreeNode, Long>> q =
            new java.util.ArrayDeque<>();
        q.offer(new java.util.AbstractMap.SimpleEntry<>(root, 1L));
        long res = 0;
        while (!q.isEmpty()) {
            int sz = q.size();
            long mn = q.peekFirst().getValue();
            long mx = mn;
            for (int i = 0; i < sz; i++) {
                java.util.AbstractMap.SimpleEntry<TreeNode, Long> cur = q.poll();
                TreeNode node = cur.getKey();
                long pos = cur.getValue();
                mx = pos;
                if (node.left != null)
                    q.offer(new java.util.AbstractMap.SimpleEntry<>(node.left, pos * 2 - 1));
                if (node.right != null)
                    q.offer(new java.util.AbstractMap.SimpleEntry<>(node.right, pos * 2));
            }
            res = Math.max(res, mx - mn + 1);
        }
        return (int) res;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
