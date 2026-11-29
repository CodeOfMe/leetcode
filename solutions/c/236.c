// 236. Lowest Common Ancestor of a Binary Tree
#include "common.h"

// 普通二叉树：DFS 建立父指针表（哈希表按节点指针索引），再走 p 的祖先链求交
struct MapNode { struct TreeNode* key; struct TreeNode* val; struct MapNode* next; };

static struct MapNode* mapGet(struct MapNode** buckets, struct TreeNode* key) {
    unsigned long h = ((unsigned long)(uintptr_t)key) % 4096;
    for (struct MapNode* m = buckets[h]; m; m = m->next)
        if (m->key == key) return m;
    return NULL;
}

static void mapPut(struct MapNode** buckets, struct TreeNode* key, struct TreeNode* val) {
    unsigned long h = ((unsigned long)(uintptr_t)key) % 4096;
    struct MapNode* m = (struct MapNode*)malloc(sizeof(struct MapNode));
    m->key = key; m->val = val; m->next = buckets[h]; buckets[h] = m;
}

struct TreeNode* lowestCommonAncestor(struct TreeNode* root, struct TreeNode* p, struct TreeNode* q) {
    struct MapNode** buckets = (struct MapNode**)calloc(4096, sizeof(struct MapNode*));
    // 用栈做深度优先搜索，直到 p、q 都进入父指针表
    struct TreeNode** stack = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * 4096);
    int top = 0;
    mapPut(buckets, root, NULL);
    stack[top++] = root;
    while (!mapGet(buckets, p) || !mapGet(buckets, q)) {
        struct TreeNode* node = stack[--top];
        if (node->left) { mapPut(buckets, node->left, node); stack[top++] = node->left; }
        if (node->right) { mapPut(buckets, node->right, node); stack[top++] = node->right; }
    }
    // 记录 p 的所有祖先
    struct MapNode** anc = (struct MapNode**)calloc(4096, sizeof(struct MapNode*));
    while (p) { mapPut(anc, p, p); p = mapGet(buckets, p)->val; }
    // 沿 q 的父链上溯，第一个出现在祖先集合里的即最近公共祖先
    while (!mapGet(anc, q)) q = mapGet(buckets, q)->val;
    free(stack);
    return q;
}
