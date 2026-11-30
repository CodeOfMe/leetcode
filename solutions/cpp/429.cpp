// 429. N-ary Tree Level Order Traversal
#include "common.h"

// N 叉树节点
class Node {
public:
    int val;
    vector<Node*> children;

    Node() {}
    Node(int _val) { val = _val; }
    Node(int _val, vector<Node*> _children) {
        val = _val;
        children = _children;
    }
};

class Solution {
public:
    // 层序遍历（BFS）：q 为当前层节点，每层收集 val，再把 children 作为下一层，直到为空。
    vector<vector<int>> levelOrder(Node* root) {
        vector<vector<int>> ret;
        if (!root) return ret;
        vector<Node*> q{root};
        while (!q.empty()) {
            vector<int> level;
            vector<Node*> next;
            for (Node* node : q) {
                level.push_back(node->val);
                for (Node* child : node->children)
                    if (child) next.push_back(child);
            }
            ret.push_back(level);
            q = next;
        }
        return ret;
    }
};
