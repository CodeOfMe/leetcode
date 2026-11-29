// 116. Populating Next Right Pointers in Each Node
#include "common.h"
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;
    Node() : val(0), left(nullptr), right(nullptr), next(nullptr) {}
    Node(int _val) : val(_val), left(nullptr), right(nullptr), next(nullptr) {}
};

class Solution {
public:
    // 队列层序遍历，记录上一节点及其层级；同层则 prev->next 指向当前
    Node* connect(Node* root) {
        if (!root) return root;
        queue<pair<Node*, int>> q;
        q.push({root, 1});
        pair<Node*, int> prev = {nullptr, 0};
        while (!q.empty()) {
            auto [curr, pos] = q.front(); q.pop();
            // 非首个且与上一节点同层，则连接
            if (prev.first && prev.second == pos) prev.first->next = curr;
            prev = {curr, pos};
            if (curr->left) q.push({curr->left, pos + 1});
            if (curr->right) q.push({curr->right, pos + 1});
        }
        return root;
    }
};
