// 133. Clone Graph
import java.util.*;

// 图节点最小定义
class Node {
    public int val;
    public List<Node> neighbors;
    public Node() { val = 0; neighbors = new ArrayList<Node>(); }
    public Node(int _val) { val = _val; neighbors = new ArrayList<Node>(); }
    public Node(int _val, ArrayList<Node> _neighbors) { val = _val; neighbors = _neighbors; }
}

class Solution {
    // 用 map 记录 val -> 新节点，DFS 递归创建副本
    public Node cloneGraph(Node node) {
        Map<Integer, Node> visited = new HashMap<>();
        return dfs(node, visited);
    }

    private Node dfs(Node node, Map<Integer, Node> visited) {
        if (node != null && !visited.containsKey(node.val)) {
            // 创建新节点并记录
            Node newNode = new Node(node.val, new ArrayList<Node>());
            visited.put(node.val, newNode);
            // 递归地为所有邻居创建副本并设置邻居列表
            for (Node n : node.neighbors) {
                Node clone = visited.containsKey(n.val) ? visited.get(n.val) : dfs(n, visited);
                newNode.neighbors.add(clone);
            }
            return newNode;
        }
        return null;
    }
}
