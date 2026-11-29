// 590. N-ary Tree Postorder Traversal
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
    // 用栈做后序遍历：根->逆序子节点入栈，最后整体反转得到后序
    vector<int> postorder(Node* root) {
        vector<int> ret;
        if (!root) return ret;
        stack<Node*> st;
        st.push(root);
        while (!st.empty()) {
            Node* node = st.top();
            st.pop();
            ret.push_back(node->val);
            // 正序压栈，弹出时即为逆序
            for (auto child : node->children) {
                if (child) st.push(child);
            }
        }
        // 整体反转得到后序
        reverse(ret.begin(), ret.end());
        return ret;
    }
};
