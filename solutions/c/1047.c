// 1047. Remove All Adjacent Duplicates In String
#include "common.h"

// 用栈：遇到与栈顶相同的字符就弹栈，否则压栈。最后栈内容即结果。
char* removeDuplicates(char* S) {
    int n = strlen(S);
    char* stack = (char*)malloc(sizeof(char) * (n + 1));
    int top = 0;
    for (int i = 0; i < n; i++) {
        if (top > 0 && stack[top - 1] == S[i]) top--;
        else stack[top++] = S[i];
    }
    stack[top] = '\0';
    return stack;
}
