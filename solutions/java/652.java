// 652. Find Duplicate Subtrees
import java.util.*;

class Solution {
    private Map<String, List<TreeNode>> nodes = new HashMap<>();  // 子树结构字符串 -> 节点列表

    // DFS：构造子树结构字符串并登记，返回该结构字符串
    private String dfs(TreeNode root) {
        if (root == null) return "null";
        String structStr = root.val + "," + dfs(root.left) + "," + dfs(root.right);
        nodes.computeIfAbsent(structStr, k -> new ArrayList<>()).add(root);
        return structStr;
    }

    // 返回所有出现多次的子树的首个根节点
    public List<TreeNode> findDuplicateSubtrees(TreeNode root) {
        nodes.clear();
        dfs(root);
        List<TreeNode> res = new ArrayList<>();
        for (List<TreeNode> list : nodes.values())
            if (list.size() > 1) res.add(list.get(0));
        return res;
    }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
