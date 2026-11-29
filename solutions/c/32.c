// 32. Longest Valid Parentheses
#include "common.h"

// 栈存索引：右括号匹配成功则出栈，否则入栈当前索引；最后加哨兵算相邻间隔
int longestValidParentheses(char* s) {
    int n = (int)strlen(s);
    int* stack = (int*)malloc(sizeof(int) * (n + 2));
    int top = 0;

    for (int i = 0; i < n; i++) {
        if (s[i] == ')' && top > 0 && s[stack[top - 1]] == '(') {
            top--; // 匹配成功，出栈
        } else {
            stack[top++] = i; // 入栈当前索引或左括号
        }
    }

    int mx = 0;
    if (top > 0) {
        // 加哨兵 -1 和 n，计算相邻索引差值
        int prev = -1;
        for (int k = 0; k < top; k++) {
            int cur = stack[k];
            if (cur - prev - 1 > mx) mx = cur - prev - 1;
            prev = cur;
        }
        if (n - prev - 1 > mx) mx = n - prev - 1;
    } else {
        // 栈为空说明全部匹配
        mx = n;
    }

    free(stack);
    return mx;
}
