// 117. Populating Next Right Pointers in Each Node II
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
    // 用虚拟头结点串起下一层，逐层用 next 横向推进，O(1) 额外空间
    Node* connect(Node* root) {
        Node dummy(-1);                      // 虚拟头结点，简化拼接
        Node* tmp = &dummy;
        Node* res = root;
        while (root) {
            while (root) {                   // 遍历当前层所有节点
                if (root->left) { tmp->next = root->left; tmp = tmp->next; }
                if (root->right) { tmp->next = root->right; tmp = tmp->next; }
                root = root->next;
            }
            root = dummy.next;               // 进入下一层首节点
            tmp = &dummy;
            dummy.next = nullptr;            // 清空，准备下一轮
        }
        return res;
    }
};
