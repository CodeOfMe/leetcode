// 227. Basic Calculator II
#include "common.h"

// 注：python3/227.py 原文件存在运行时错误（num 未初始化、二次处理 int），
// 这里按其结构意图忠实移植：栈保存数字，遇到 * / 立即结算，最后对栈求和。
int calculate(char* s) {
    int n = (int)strlen(s);
    int* stack = (int*)malloc(sizeof(int) * (n + 1));
    int top = 0;           // 栈大小
    long long num = 0;
    char op = '+';         // 上一个运算符
    for (int i = 0; i <= n; i++) {
        char c = (i < n) ? s[i] : '+';
        if (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
        } else if (c != ' ') {
            // 用上一个运算符把 num 压栈（* / 立即结算）
            if (op == '+') stack[top++] = (int)num;
            else if (op == '-') stack[top++] = (int)-num;
            else if (op == '*') stack[top - 1] = (int)(stack[top - 1] * num);
            else stack[top - 1] = (int)(stack[top - 1] / num);  // C 整除向零截断
            num = 0;
            op = c;
        }
    }
    long long sum = 0;
    for (int i = 0; i < top; i++) sum += stack[i];
    free(stack);
    return (int)sum;
}
