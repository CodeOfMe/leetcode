// 708. Insert into a Sorted Circular Linked List
#include "common.h"
class Node {
public:
    int val;
    Node* next;
    Node(int v) : val(v), next(NULL) {}
};

class Solution {
public:
    Node* insert(Node* head, int insertVal) {
        if (!head) {
            Node* node = new Node(insertVal);
            node->next = node;
            return node;
        }
        Node *root = head, *mn, *mx;
        Node mnNode(INT_MAX), mxNode(INT_MIN);
        mn = &mnNode; mx = &mxNode;
        while (true) {
            if (head->val > mx->val) mx = head;
            if (head->val < mn->val) mn = head;
            if ((head->val <= insertVal && insertVal <= head->next->val) ||
                (insertVal >= head->val && head->val > head->next->val)) {
                Node* node = new Node(insertVal);
                node->next = head->next;
                head->next = node;
                return root;
            }
            head = head->next;
            if (head == root) break;
        }
        Node* node = new Node(insertVal);
        if (insertVal > mx->val) {
            node->next = mx->next;
            mx->next = node;
        } else {
            node->next = mn->next;
            mn->next = node;
            swap(mn->val, node->val);
        }
        return root;
    }
};
