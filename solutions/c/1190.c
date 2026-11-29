// 1190. Reverse Substrings Between Each Pair of Parentheses
#include "common.h"

// 用栈保存每层的字符串片段；遇 ')' 弹出当前层翻转后拼回上一层
char* reverseParentheses(char* s) {
    int n = strlen(s);
    // 栈：每层用一个动态字符缓冲
    char** stack = (char**)malloc(sizeof(char*) * (n + 1));
    int* len = (int*)malloc(sizeof(int) * (n + 1));
    int* cap = (int*)malloc(sizeof(int) * (n + 1));
    int top = 0;
    stack[0] = (char*)malloc(n + 1); len[0] = 0; cap[0] = n + 1; stack[0][0] = 0;

    for (int idx = 0; idx < n; idx++) {
        char c = s[idx];
        if (c == '(') {
            top++;
            stack[top] = (char*)malloc(n + 1); len[top] = 0; cap[top] = n + 1; stack[top][0] = 0;
        } else if (c == ')') {
            // 取出栈顶并翻转，拼回上一层
            int l = len[top];
            for (int a = 0, b = l - 1; a < b; a++, b--) {
                char t = stack[top][a]; stack[top][a] = stack[top][b]; stack[top][b] = t;
            }
            for (int a = 0; a < l; a++) stack[top - 1][len[top - 1]++] = stack[top][a];
            stack[top - 1][len[top - 1]] = 0;
            free(stack[top]);
            top--;
        } else {
            stack[top][len[top]++] = c;
            stack[top][len[top]] = 0;
        }
    }

    char* res = (char*)malloc(len[0] + 1);
    strcpy(res, stack[0]);
    for (int t = 0; t <= top; t++) free(stack[t]);
    free(stack); free(len); free(cap);
    return res;
}
