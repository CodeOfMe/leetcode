// 559. Maximum Depth of N-ary Tree
#include "common.h"

// N 叉树节点
class Node {
public:
    int val;
    vector<Node*> children;
    Node() : val(0) {}
    Node(int _val) : val(_val) {}
    Node(int _val, vector<Node*> _children) : val(_val), children(_children) {}
};

class Solution {
public:
    // 递归求最大深度：叶子返回 1，否则 1 + 各子树最大深度
    int maxDepth(Node* root) {
        if (!root) return 0;
        int best = 1;  // 当前层至少贡献 1
        for (Node* c : root->children) best = max(best, 1 + maxDepth(c));
        return best;
    }
};
