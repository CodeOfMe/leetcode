// 558. Intersection of Two Quad Trees
#include "common.h"

// 四叉树节点：val/isLeaf 为布尔，非叶子有四个子区域
struct Node {
    int val;
    int isLeaf;
    struct Node* topLeft;
    struct Node* topRight;
    struct Node* bottomLeft;
    struct Node* bottomRight;
};

// 递归求两棵四叉树的按位或交集：
// 若 q1 是叶子，返回 q1（其 val 为真）否则 q2；q2 叶子同理；
// 否则递归四个象限，若结果都是叶子且值相同则合并成一个叶子
struct Node* intersect(struct Node* quadTree1, struct Node* quadTree2) {
    if (quadTree1->isLeaf) {
        return quadTree1->val ? quadTree1 : quadTree2;
    } else if (quadTree2->isLeaf) {
        return quadTree2->val ? quadTree2 : quadTree1;
    }
    struct Node* tLeft = intersect(quadTree1->topLeft, quadTree2->topLeft);
    struct Node* tRight = intersect(quadTree1->topRight, quadTree2->topRight);
    struct Node* bLeft = intersect(quadTree1->bottomLeft, quadTree2->bottomLeft);
    struct Node* bRight = intersect(quadTree1->bottomRight, quadTree2->bottomRight);

    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    if (tLeft->isLeaf && tRight->isLeaf && bLeft->isLeaf && bRight->isLeaf &&
        tLeft->val == tRight->val && tLeft->val == bLeft->val && tLeft->val == bRight->val) {
        // 合并为一个叶子节点
        node->val = tLeft->val;
        node->isLeaf = 1;
        node->topLeft = node->topRight = node->bottomLeft = node->bottomRight = NULL;
    } else {
        // 非叶子节点
        node->val = 0;
        node->isLeaf = 0;
        node->topLeft = tLeft;
        node->topRight = tRight;
        node->bottomLeft = bLeft;
        node->bottomRight = bRight;
    }
    return node;
}
