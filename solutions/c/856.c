// 856. Score of Parentheses
#include "common.h"

// 栈解法：遇左括号压 0，遇右括号弹栈计算子式分数
int scoreOfParentheses(char* s) {
    int n = (int)strlen(s);
    int* stack = (int*)malloc(sizeof(int) * n);
    int top = 0, res = 0;
    for (int i = 0; i < n; i++) {
        if (s[i] == '(') {
            stack[top++] = 0;   // 对应其右括号的分值先设 0
        } else {
            // add = 2 * pop or 1（pop 为 0 时取 1）
            int add = 2 * stack[--top];
            if (add == 0) add = 1;
            if (top > 0) stack[top - 1] += add;
            else res += add;
        }
    }
    free(stack);
    return res;
}
