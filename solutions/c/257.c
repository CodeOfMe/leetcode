// 257. Binary Tree Paths
#include "common.h"

// 深度优先搜索，遇到叶子节点就记录一条 "a->b->c" 形式的路径
// 结果字符串数组用动态数组收集，每条路径是独立 malloc 的字符串
static char** res;
static int resSize, resCap;

static void addPath(const char* path) {
    if (resSize == resCap) { resCap *= 2; res = realloc(res, sizeof(char*) * resCap); }
    res[resSize++] = strdup(path);
}

static void dfs(struct TreeNode* node, char* path) {
    if (!node->left && !node->right) { addPath(path); return; }
    char buf[256];
    if (node->left) {
        sprintf(buf, "%s->%d", path, node->left->val);
        dfs(node->left, buf);
    }
    if (node->right) {
        sprintf(buf, "%s->%d", path, node->right->val);
        dfs(node->right, buf);
    }
}

char** binaryTreePaths(struct TreeNode* root, int* returnSize) {
    *returnSize = 0;
    resCap = 16;
    res = (char**)malloc(sizeof(char*) * resCap);
    if (!root) return res;
    char path[256];
    sprintf(path, "%d", root->val);
    dfs(root, path);
    *returnSize = resSize;
    return res;
}
