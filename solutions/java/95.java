// 95. Unique Binary Search Trees II
import java.util.*;

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode() {}
    TreeNode(int val) { this.val = val; }
}

class Solution {
    // 深度优先，构造值域 [l, r] 上的所有 BST
    private List<TreeNode> dfs(int l, int r) {
        List<TreeNode> arr = new ArrayList<>();
        if (r < l) {
            arr.add(null); // 边界条件：空节点
            return arr;
        }

        for (int m = l; m <= r; m++) { // 枚举每个可能的根节点值
            List<TreeNode> left = dfs(l, m - 1);   // 左子树的所有情况
            List<TreeNode> right = dfs(m + 1, r);  // 右子树的所有情况

            for (TreeNode lNode : left) {
                for (TreeNode rNode : right) {
                    TreeNode newTree = new TreeNode(m); // 构造新的根节点
                    newTree.left = lNode;              // 左子树连接到新节点
                    newTree.right = rNode;             // 右子树连接到新节点
                    arr.add(newTree);                  // 收集所有可能的树结构
                }
            }
        }
        return arr;
    }

    // 生成 1..n 的所有结构不同的二叉搜索树
    public List<TreeNode> generateTrees(int n) {
        List<TreeNode> result = dfs(1, n);
        // 如果结果中只有一个空节点，返回空列表；否则返回所有树结构
        if (result.size() == 1 && result.get(0) == null) return new ArrayList<>();
        return result;
    }
}
