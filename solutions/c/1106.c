// 1106. Parsing A Boolean Expression
#include "common.h"

// 用栈求值：值以 '0'/'1' 入栈，运算符与左括号原样入栈
bool parseBoolExpr(char* expression) {
    int n = (int)strlen(expression);
    char* stack = (char*)malloc(n);
    int top = 0;

    for (int i = 0; i < n; i++) {
        char c = expression[i];
        if (c == ')') {
            // 弹出括号内的所有值直到 '('，按运算符归约
            bool all = true, any = false, notv = false;
            while (stack[top - 1] != '(') {
                bool b = (stack[--top] == '1');
                all = all && b;
                any = any || b;
                notv = !b;
            }
            top--;              // 弹出 '('
            char op = stack[--top];
            char result;
            if (op == '&') result = all ? '1' : '0';
            else if (op == '|') result = any ? '1' : '0';
            else result = notv ? '1' : '0';   // '!'
            stack[top++] = result;
        } else if (c != ',') {
            if (c == 't') stack[top++] = '1';
            else if (c == 'f') stack[top++] = '0';
            else stack[top++] = c;   // '!', '&', '|', '('
        }
    }
    bool r = (stack[top - 1] == '1');
    free(stack);
    return r;
}
