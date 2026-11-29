// 1261. Find Elements in a Contaminated Binary Tree
#include "common.h"

// 还原后的所有节点值排序存放，find 用二分查找
typedef struct { int* nums; int size; int cap; } FindElements;

static int cmp_int(const void* a, const void* b) {
    return (*(const int*)a) - (*(const int*)b);
}

// 按 contaminated 规则还原：左子 = 2*real+1，右子 = 2*real+2，并收集所有值
static void dfs(struct TreeNode* node, int real, FindElements* obj) {
    if (!node) return;
    node->val = real;
    if (obj->size == obj->cap) {
        obj->cap = obj->cap ? obj->cap * 2 : 16;
        obj->nums = (int*)realloc(obj->nums, obj->cap * sizeof(int));
    }
    obj->nums[obj->size++] = real;
    dfs(node->left, real * 2 + 1, obj);
    dfs(node->right, real * 2 + 2, obj);
}

FindElements* findElementsCreate(struct TreeNode* root) {
    FindElements* obj = (FindElements*)malloc(sizeof(FindElements));
    obj->nums = NULL; obj->size = 0; obj->cap = 0;
    dfs(root, 0, obj);
    qsort(obj->nums, obj->size, sizeof(int), cmp_int);
    return obj;
}

bool findElementsFind(FindElements* obj, int target) {
    int lo = 0, hi = obj->size - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (obj->nums[mid] == target) return true;
        if (obj->nums[mid] < target) lo = mid + 1; else hi = mid - 1;
    }
    return false;
}

void findElementsFree(FindElements* obj) {
    free(obj->nums);
    free(obj);
}
