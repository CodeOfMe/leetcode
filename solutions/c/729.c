// 729. My Calendar I
#include "common.h"

// 二叉树节点，用于保存已预定的时间区间
typedef struct CalNode {
    int s, e;                // 起始 / 结束时间
    struct CalNode *left, *right;
} CalNode;

typedef struct {
    CalNode* root;           // 根节点，初始为空
} MyCalendar;

static CalNode* calNodeNew(int s, int e) {
    CalNode* nd = (CalNode*)malloc(sizeof(CalNode));
    nd->s = s; nd->e = e;
    nd->left = NULL; nd->right = NULL;
    return nd;
}

// 递归地在二叉树中预定时间，返回是否成功
static bool bookHelper(int s, int e, CalNode* node) {
    if (s >= node->e) {
        // 新预定在当前节点之后
        if (node->right) return bookHelper(s, e, node->right);
        node->right = calNodeNew(s, e);
        return true;
    } else if (e <= node->s) {
        // 新预定在当前节点之前
        if (node->left) return bookHelper(s, e, node->left);
        node->left = calNodeNew(s, e);
        return true;
    }
    return false;  // 时间冲突
}

MyCalendar* myCalendarCreate() {
    MyCalendar* obj = (MyCalendar*)malloc(sizeof(MyCalendar));
    obj->root = NULL;
    return obj;
}

bool myCalendarBook(MyCalendar* obj, int start, int end) {
    // 根节点为空则初始化树并返回成功
    if (!obj->root) {
        obj->root = calNodeNew(start, end);
        return true;
    }
    return bookHelper(start, end, obj->root);
}

static void freeCalNode(CalNode* node) {
    if (!node) return;
    freeCalNode(node->left);
    freeCalNode(node->right);
    free(node);
}

void myCalendarFree(MyCalendar* obj) {
    freeCalNode(obj->root);
    free(obj);
}
