// 988. Smallest String Starting From Leaf
#include "common.h"

// 递归：把当前节点字符前插到已拼好的字符串前面
static void addChar(char* buf, int* len, char c) {
    // 把 buf 整体右移一位，把 c 放到最前
    for (int i = *len; i >= 1; i--) buf[i] = buf[i - 1];
    buf[0] = c;
    (*len)++;
    buf[*len] = '\0';
}

static void dfs(struct TreeNode* root, char* path, int* plen, char* best) {
    char c = (char)('a' + root->val);
    addChar(path, plen, c);
    if (!root->left && !root->right) {
        // 到达叶子：与当前最优比较，取字典序较小者
        if (best[0] == '\0' || strcmp(path, best) < 0)
            strcpy(best, path);
    } else {
        if (root->left) dfs(root->left, path, plen, best);
        if (root->right) dfs(root->right, path, plen, best);
    }
    // 回溯
    (*plen)--;
    path[*plen] = '\0';
}

char* smallestFromLeaf(struct TreeNode* root) {
    char* path = (char*)malloc(26);
    path[0] = '\0';
    int plen = 0;
    char* best = (char*)malloc(26);
    best[0] = '\0';
    dfs(root, path, &plen, best);
    free(path);
    return best;
}
