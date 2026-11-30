// 133. Clone Graph
#include "common.h"

// 本题节点带 neighbors 列表，common.h 未定义，自行给出最小定义
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() { val = 0; neighbors = vector<Node*>(); }
    Node(int _val) { val = _val; neighbors = vector<Node*>(); }
    Node(int _val, vector<Node*> _neighbors) { val = _val; neighbors = _neighbors; }
};

class Solution {
public:
    // 用哈希表记录 val -> 新节点，DFS 递归创建副本
    Node* cloneGraph(Node* node) {
        unordered_map<int, Node*> visited;
        return dfs(node, visited);
    }

private:
    Node* dfs(Node* node, unordered_map<int, Node*>& visited) {
        if (node && visited.find(node->val) == visited.end()) {
            // 创建新节点并记录
            Node* newNode = new Node(node->val, {});
            visited[node->val] = newNode;
            // 递归地为所有邻居创建副本并设置邻居列表
            for (Node* n : node->neighbors) {
                auto it = visited.find(n->val);
                newNode->neighbors.push_back(it != visited.end() ? it->second : dfs(n, visited));
            }
            return newNode;
        }
        return nullptr;
    }
};
