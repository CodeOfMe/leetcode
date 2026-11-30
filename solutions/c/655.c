// 655. Print Binary Tree
#include "common.h"

// 忠实还原 Python：traverse 计算列数（宽度），栈按层推进，节点位置用 padding 折半推导。
static int traverse(struct TreeNode* node) {
    if (!node) return 0;
    int l = traverse(node->left), r = traverse(node->right);
    return (l > r ? l : r) * 2 + 1;
}

char** printTree(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    int width = traverse(root); // Python 里变量名 height，实为每行列数
    *returnSize = 0;
    *returnColumnSizes = (int*)malloc(sizeof(int) * 1);
    if (!root) return NULL; // 空树对应 Python 的空结果

    // 每行的字符串先存到临时二维表，最后展平成 LeetCode 要求的 char** 一维数组
    int cap = 16, rows = 0;
    char*** out = (char***)malloc(sizeof(char**) * cap);

    struct TreeNode** stack = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * width);
    int* pos = (int*)malloc(sizeof(int) * width); // 对应 Python 的 dic：每个节点所在列

    stack[0] = root; pos[0] = width / 2;
    int top = 1;
    int padding = width / 2;

    while (top > 0) {
        char** row = (char**)malloc(sizeof(char*) * width);
        for (int i = 0; i < width; i++) {
            row[i] = (char*)malloc(1); row[i][0] = '\0';
        }
        struct TreeNode** tmp = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * width);
        int* tmpPos = (int*)malloc(sizeof(int) * width);
        int top2 = 0;
        padding = padding / 2;

        for (int i = 0; i < top; i++) {
            struct TreeNode* node = stack[i];
            int p = pos[i];
            char buf[16]; snprintf(buf, sizeof(buf), "%d", node->val);
            row[p] = (char*)realloc(row[p], strlen(buf) + 1);
            strcpy(row[p], buf);
            if (node->left) { tmp[top2] = node->left; tmpPos[top2] = p - padding - 1; top2++; }
            if (node->right) { tmp[top2] = node->right; tmpPos[top2] = p + padding + 1; top2++; }
        }
        if (rows == cap) { cap *= 2; out = (char***)realloc(out, sizeof(char**) * cap); }
        out[rows++] = row;
        free(stack); free(pos);
        stack = tmp; pos = tmpPos; top = top2;
    }
    free(stack); free(pos);

    // 展平：char** 长度为 rows*width，每行 width 个字符串依次排列
    char** flat = (char**)malloc(sizeof(char*) * rows * width);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < width; j++)
            flat[i * width + j] = out[i][j];
    free(out);

    *returnSize = rows;
    *returnColumnSizes = (int*)malloc(sizeof(int) * rows);
    for (int i = 0; i < rows; i++) (*returnColumnSizes)[i] = width;
    return flat;
}
