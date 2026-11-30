// 331. Verify Preorder Serialization of a Binary Tree
#include "common.h"

// 判断前序序列化（逗号分隔，'#' 表示空节点）能否构成有效二叉树
bool isValidSerialization(char* preorder) {
    size_t cap = strlen(preorder) + 1;
    // 栈里只记录每个 token 是否为 '#'（数字节点与空节点只需区分是否为 '#'）
    bool* stack = (bool*)malloc(cap);
    int top = 0;

    char* tok = strtok(preorder, ",");
    while (tok != NULL) {
        // 将当前 token 压入栈中
        stack[top++] = (tok[0] == '#');

        // 当栈顶两个元素都是 '#' 时，说明凑成一个完整子树，进行归约
        while (top > 1 && stack[top - 1] && stack[top - 2]) {
            top -= 2; // 弹出栈顶的两个 '#'

            // 如果此时栈为空，则当前序列无法构成有效二叉树
            if (top == 0) { free(stack); return false; }

            top -= 1;          // 弹出父节点
            stack[top++] = true; // 压入一个 '#' 表示该节点的子树已处理完
        }
        tok = strtok(NULL, ",");
    }

    // 最终栈只应剩下一个 '#'，说明可构成有效二叉树
    bool ok = (top == 1 && stack[0]);
    free(stack);
    return ok;
}
