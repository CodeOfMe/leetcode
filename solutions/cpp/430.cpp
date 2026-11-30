// 430. Flatten a Multilevel Doubly Linked List
#include "common.h"

// 多维双向链表节点：prev/next/child 三个指针
class Node {
public:
    int val;
    Node* prev;
    Node* next;
    Node* child;
};

class Solution {
public:
    // 用一个节点栈 DFS 下钻 child 分支，忠实还原 Python 的迭代栈写法
    Node* flatten(Node* head) {
        stack<Node*> st;
        Node* cur = head;
        Node* root = head;
        while (!st.empty() || cur) {
            if (cur->child) {
                if (cur->next) st.push(cur->next);
                Node* newn = cur->child;
                newn->prev = cur;
                cur->child = nullptr;
                cur->next = newn;
                cur = newn;
            } else if (!cur->next && !st.empty()) {
                cur->next = st.top(); st.pop();
                cur->next->prev = cur;
                cur = cur->next;
            } else {
                cur = cur->next;
            }
        }
        return root;
    }
};
