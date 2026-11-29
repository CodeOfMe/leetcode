// 894. All Possible Full Binary Trees
#include "common.h"

// 递归生成结点数为 n 的所有满二叉树，收集到 out[*cnt]
static void constr(int n, struct TreeNode*** out, int* cnt) {
    if (n == 1) {                                       // 单叶
        struct TreeNode* t = (struct TreeNode*)malloc(sizeof(struct TreeNode));
        t->val = 0; t->left = t->right = NULL;
        (*out)[(*cnt)++] = t;
        return;
    }
    for (int i = 1; i < n; i += 2) {                    // 左子树结点数 i，右为 n-i-1
        struct TreeNode** ls = NULL; int lc = 0;
        struct TreeNode** rs = NULL; int rc = 0;
        constr(i, &ls, &lc);
        constr(n - i - 1, &rs, &rc);
        for (int a = 0; a < lc; a++) {
            for (int b = 0; b < rc; b++) {
                struct TreeNode* m = (struct TreeNode*)malloc(sizeof(struct TreeNode));
                m->val = 0;
                m->left = ls[a];                        // 每棵树各取一份引用
                m->right = rs[b];
                struct TreeNode* copy = (struct TreeNode*)malloc(sizeof(struct TreeNode));
                *copy = *m; free(m);
                (*out) = (struct TreeNode**)realloc(*out, sizeof(struct TreeNode*) * (*cnt + 1));
                (*out)[(*cnt)++] = copy;
            }
        }
        free(ls); free(rs);
    }
}

struct TreeNode** allPossibleFBT(int n, int* returnSize) {
    struct TreeNode** out = NULL; int cnt = 0;
    constr(n, &out, &cnt);
    *returnSize = cnt;
    return out;
}
