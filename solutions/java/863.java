// 863. All Nodes Distance K in Binary Tree
import java.util.*;
class TreeNode { int val; TreeNode left, right; TreeNode(int v){val=v;} }

class Solution {
    // 邻接表：父子双向连边
    private void dfs(TreeNode node, Map<TreeNode, List<TreeNode>> adj) {
        if (node.left != null) {
            adj.computeIfAbsent(node, k -> new ArrayList<>()).add(node.left);
            adj.computeIfAbsent(node.left, k -> new ArrayList<>()).add(node);
            dfs(node.left, adj);
        }
        if (node.right != null) {
            adj.computeIfAbsent(node, k -> new ArrayList<>()).add(node.right);
            adj.computeIfAbsent(node.right, k -> new ArrayList<>()).add(node);
            dfs(node.right, adj);
        }
    }

    // dfs2 查找距离 target 为 K 的节点，d 为当前深度
    private void dfs2(TreeNode node, int d, int K, Map<TreeNode, List<TreeNode>> adj,
                      Set<TreeNode> visited, List<Integer> res) {
        if (d < K) {
            visited.add(node);
            for (TreeNode v : adj.getOrDefault(node, new ArrayList<>()))
                if (!visited.contains(v)) dfs2(v, d + 1, K, adj, visited, res);
            visited.remove(node); // 回溯
        } else {
            res.add(node.val);
        }
    }

    // 返回所有与 target 距离为 K 的节点值
    public List<Integer> distanceK(TreeNode root, TreeNode target, int K) {
        Map<TreeNode, List<TreeNode>> adj = new HashMap<>();
        dfs(root, adj);
        Set<TreeNode> visited = new HashSet<>();
        List<Integer> res = new ArrayList<>();
        dfs2(target, 0, K, adj, visited, res);
        return res;
    }
}
