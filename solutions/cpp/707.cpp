// 707. Design Linked List
#include "common.h"

struct DNode {
    int val;
    DNode *pre, *next;
    DNode(int x) : val(x), pre(NULL), next(NULL) {}
};

class MyLinkedList {
    DNode* head;
    DNode* tail;
    int size;

    // 在 preNode 之后插入新节点
    void add(DNode* preNode, int val) {
        DNode* node = new DNode(val);
        node->pre = preNode;
        node->next = preNode->next;
        preNode->next->pre = node;
        preNode->next = node;
        size++;
    }
    // 移除指定节点
    void remove(DNode* node) {
        node->pre->next = node->next;
        node->next->pre = node->pre;
    }
    // 从 cur 向后走 (end-start) 步
    DNode* forward(int start, int end, DNode* cur) {
        while (start != end) { start++; cur = cur->next; }
        return cur;
    }
    // 从 cur 向前走 (start-end) 步
    DNode* backward(int start, int end, DNode* cur) {
        while (start != end) { start--; cur = cur->pre; }
        return cur;
    }
public:
    // 头尾哨兵节点
    MyLinkedList() {
        head = new DNode(-1);
        tail = new DNode(-1);
        head->next = tail;
        tail->pre = head;
        size = 0;
    }

    int get(int index) {
        if (index >= 0 && index <= size / 2)
            return forward(0, index, head->next)->val;
        else if (size / 2 < index && index < size)
            return backward(size - 1, index, tail->pre)->val;
        return -1;
    }

    void addAtHead(int val) { add(head, val); }

    void addAtTail(int val) { add(tail->pre, val); }

    void addAtIndex(int index, int val) {
        if (index >= 0 && index <= size / 2)
            add(forward(0, index, head->next)->pre, val);
        else if (size / 2 < index && index <= size)
            add(backward(size, index, tail)->pre, val);
    }

    void deleteAtIndex(int index) {
        if (index >= 0 && index <= size / 2) {
            remove(forward(0, index, head->next)); size--;
        } else if (size / 2 < index && index < size) {
            remove(backward(size - 1, index, tail->pre)); size--;
        }
    }
};
