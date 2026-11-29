// 707. Design Linked List
#include "common.h"

typedef struct DNode { int val; struct DNode* pre; struct DNode* next; } DNode;

typedef struct {
    DNode* head;
    DNode* tail;
    int size;
} MyLinkedList;

static DNode* dnodeCreate(int val) {
    DNode* n = (DNode*)malloc(sizeof(DNode));
    n->val = val; n->next = NULL; n->pre = NULL;
    return n;
}

// 头尾哨兵节点
MyLinkedList* myLinkedListCreate() {
    MyLinkedList* obj = (MyLinkedList*)malloc(sizeof(MyLinkedList));
    obj->head = dnodeCreate(-1);
    obj->tail = dnodeCreate(-1);
    obj->head->next = obj->tail;
    obj->tail->pre = obj->head;
    obj->size = 0;
    return obj;
}

// 在 preNode 之后插入新节点
static void add(MyLinkedList* obj, DNode* preNode, int val) {
    DNode* node = dnodeCreate(val);
    node->pre = preNode;
    node->next = preNode->next;
    preNode->next->pre = node;
    preNode->next = node;
    obj->size++;
}

// 移除指定节点
static void removeNode(DNode* node) {
    node->pre->next = node->next;
    node->next->pre = node->pre;
}

// 从 cur 向后走 (end-start) 步
static DNode* forward(int start, int end, DNode* cur) {
    while (start != end) { start++; cur = cur->next; }
    return cur;
}

// 从 cur 向前走 (start-end) 步
static DNode* backward(int start, int end, DNode* cur) {
    while (start != end) { start--; cur = cur->pre; }
    return cur;
}

int myLinkedListGet(MyLinkedList* obj, int index) {
    if (index >= 0 && index <= obj->size / 2)
        return forward(0, index, obj->head->next)->val;
    else if (obj->size / 2 < index && index < obj->size)
        return backward(obj->size - 1, index, obj->tail->pre)->val;
    return -1;
}

void myLinkedListAddAtHead(MyLinkedList* obj, int val) { add(obj, obj->head, val); }

void myLinkedListAddAtTail(MyLinkedList* obj, int val) { add(obj, obj->tail->pre, val); }

void myLinkedListAddAtIndex(MyLinkedList* obj, int index, int val) {
    if (index >= 0 && index <= obj->size / 2)
        add(obj, forward(0, index, obj->head->next)->pre, val);
    else if (obj->size / 2 < index && index <= obj->size)
        add(obj, backward(obj->size, index, obj->tail)->pre, val);
}

void myLinkedListDeleteAtIndex(MyLinkedList* obj, int index) {
    if (index >= 0 && index <= obj->size / 2) {
        DNode* node = forward(0, index, obj->head->next);
        removeNode(node); obj->size--;
    } else if (obj->size / 2 < index && index < obj->size) {
        DNode* node = backward(obj->size - 1, index, obj->tail->pre);
        removeNode(node); obj->size--;
    }
}

void myLinkedListFree(MyLinkedList* obj) {
    DNode* cur = obj->head;
    while (cur) { DNode* nxt = cur->next; free(cur); cur = nxt; }
    free(obj);
}
