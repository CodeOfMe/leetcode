// 1111. Maximum Nesting Depth of Two Valid Parentheses Strings
#include "common.h"

// 用栈配对括号，把交替的一对对括号标记为深度 1
int* maxDepthAfterSplit(char* seq, int* returnSize) {
    int n = (int)strlen(seq);
    int* stack = (int*)malloc(sizeof(int) * n);
    int top = 0;
    int* res = (int*)calloc(n, sizeof(int));
    *returnSize = n;

    for (int i = 0; i < n; i++) {
        if (seq[i] == '(') {
            // 上一段若属于另一棵树(栈顶为负)则本对归 A(正)，否则归 B(负)
            stack[top++] = (top == 0 || stack[top - 1] < 0) ? i : -i;
        } else {
            int ind = stack[--top];
            if (ind >= 0) {
                res[i] = res[ind] = 1;   // 这对括号分到深度 1
            }
        }
    }
    free(stack);
    return res;
}
