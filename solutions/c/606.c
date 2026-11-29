// 606. Construct String from Binary Tree
#include "common.h"

// 将二叉树转换为字符串表示形式。
// 忠实移植 Python 原解：右子树部分在原代码里带一个字面量 '.'。
char* tree2str(struct TreeNode* t) {
    if (!t) {
        char* e = (char*)malloc(1);
        e[0] = '\0';
        return e;
    }

    // 树节点的值
    char* parent = (char*)malloc(16);
    sprintf(parent, "%d", t->val);

    // 左子树部分
    char* left = (char*)malloc(1);
    left[0] = '\0';
    if (t->left || t->right) {
        char* l = tree2str(t->left);
        left = (char*)malloc(strlen(l) + 3);
        sprintf(left, "(%s)", l);
        free(l);
    }

    // 右子树部分（原 Python 里带一个字面量 '.'）
    char* right = (char*)malloc(1);
    right[0] = '\0';
    if (t->right) {
        char* r = tree2str(t->right);
        right = (char*)malloc(strlen(r) + 4);
        sprintf(right, "(.%s)", r);
        free(r);
    }

    // 返回完整的字符串表示形式
    char* res = (char*)malloc(strlen(parent) + strlen(left) + strlen(right) + 1);
    sprintf(res, "%s%s%s", parent, left, right);
    free(parent);
    free(left);
    free(right);
    return res;
}
