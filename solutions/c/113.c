// 113. Path Sum II
#include "common.h"

// 收集结果集合的简易动态数组
struct Res {
    int** data;        // 每条路径是一个 int*
    int* colSizes;     // 每条路径长度
    int size, cap;
};

// 把 path[0..len-1] 复制一条加入结果
static void pushPath(struct Res* res, const int* path, int len) {
    int* p = (int*)malloc(sizeof(int) * len);
    for (int i = 0; i < len; i++) p[i] = path[i];
    if (res->size == res->cap) {
        res->cap = res->cap ? res->cap * 2 : 4;
        res->data = (int**)realloc(res->data, sizeof(int*) * res->cap);
        res->colSizes = (int*)realloc(res->colSizes, sizeof(int) * res->cap);
    }
    res->data[res->size] = p;
    res->colSizes[res->size] = len;
    res->size++;
}

// 先序遍历：path 为容量足够（节点数）的路径缓冲，按索引写入，回溯即覆盖
static void traverse(struct TreeNode* node, int* path, int len,
                     int target, int residue, struct Res* res) {
    if (!node) return;
    path[len] = node->val;
    if (!node->left && !node->right && residue + node->val == target) {
        pushPath(res, path, len + 1);   // 命中，整条根到叶路径入结果
        return;
    }
    traverse(node->left, path, len + 1, target, residue + node->val, res);
    traverse(node->right, path, len + 1, target, residue + node->val, res);
}

int** pathSum(struct TreeNode* root, int targetSum, int* returnSize, int** returnColumnSizes) {
    struct Res res = {NULL, NULL, 0, 0};
    // 路径缓冲取固定上限（树深不超过节点数，LeetCode 节点上界内），
    // 因为递归中按索引写入，若中途 realloc 会使上层持有指针失效。
    int cap = 6000;
    int* path = (int*)malloc(sizeof(int) * cap);
    traverse(root, path, 0, targetSum, 0, &res);
    free(path);
    *returnSize = res.size;
    *returnColumnSizes = res.colSizes;
    return res.data;
}
