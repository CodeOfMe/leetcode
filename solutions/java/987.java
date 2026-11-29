// 987. Vertical Order Traversal of a Binary Tree
import java.util.*;

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}

class Solution {
    List<int[]> arr = new ArrayList<>();  // (x, y, val)

    void dfs(TreeNode node, int x, int y) {
        if (node == null) return;
        arr.add(new int[]{x, y, node.val});
        dfs(node.left, x - 1, y + 1);
        dfs(node.right, x + 1, y + 1);
    }

    public List<List<Integer>> verticalTraversal(TreeNode root) {
        dfs(root, 0, 0);
        // 按 x，再 y，再 val 排序
        arr.sort((a, b) -> a[0] != b[0] ? a[0] - b[0] : (a[1] != b[1] ? a[1] - b[1] : a[2] - b[2]));
        List<List<Integer>> res = new ArrayList<>();
        // 按 x 分组
        int i = 0, n = arr.size();
        while (i < n) {
            int j = i;
            while (j < n && arr.get(j)[0] == arr.get(i)[0]) j++;
            List<Integer> g = new ArrayList<>();
            for (int k = i; k < j; k++) g.add(arr.get(k)[2]);
            res.add(g);
            i = j;
        }
        return res;
    }
}
