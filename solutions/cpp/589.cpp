// 589. N-ary Tree Preorder Traversal
#include "common.h"

class Node {
public:
    int val;
    vector<Node*> children;

    Node() {}
    Node(int _val) { val = _val; }
    Node(int _val, vector<Node*> _children) { val = _val; children = _children; }
};

class Solution {
public:
    // 用队列做前序遍历：每次取出队首，依次把子节点插到队首
    vector<int> preorder(Node* root) {
        vector<int> ret;
        if (!root) return ret;
        deque<Node*> q;
        q.push_back(root);
        while (!q.empty()) {
            Node* node = q.front();
            q.pop_front();
            ret.push_back(node->val);
            // 把 children 逆序放到队首，保证从左到右弹出
            for (int i = (int)node->children.size() - 1; i >= 0; i--) {
                q.push_front(node->children[i]);
            }
        }
        return ret;
    }
};
