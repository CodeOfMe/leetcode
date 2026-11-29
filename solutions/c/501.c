// 501. Mode in Binary Search Tree
#include "common.h"

// 忠实还原 Python：先序遍历所有节点统计频次（按首次出现顺序保存键），
// 再取频次等于最大频次的所有节点值。
typedef struct { int key; int cnt; } Pair;
static Pair g_pairs[512];
static int g_npairs = 0;

static void count_val(int v) {
    for (int i = 0; i < g_npairs; i++) { if (g_pairs[i].key == v) { g_pairs[i].cnt++; return; } }
    g_pairs[g_npairs].key = v; g_pairs[g_npairs].cnt = 1; g_npairs++;
}

static void traverse(struct TreeNode* node) {
    if (!node) return;
    count_val(node->val);
    traverse(node->left);
    traverse(node->right);
}

int* findMode(struct TreeNode* root, int* returnSize) {
    g_npairs = 0;
    traverse(root);
    int mx = 0;
    for (int i = 0; i < g_npairs; i++) if (g_pairs[i].cnt > mx) mx = g_pairs[i].cnt;
    int* res = (int*)malloc(sizeof(int) * (g_npairs > 0 ? g_npairs : 1));
    int cnt = 0;
    for (int i = 0; i < g_npairs; i++) if (g_pairs[i].cnt == mx) res[cnt++] = g_pairs[i].key;
    *returnSize = cnt;
    return res;
}
