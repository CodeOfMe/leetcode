// 150. Evaluate Reverse Polish Notation
#include "common.h"

int evalRPN(char** tokens, int tokensSize) {
    // 使用栈来处理逆波兰表达式
    int* stack = malloc(sizeof(int) * (tokensSize > 0 ? tokensSize : 1));
    int top = 0;

    for (int i = 0; i < tokensSize; i++) {
        char* token = tokens[i];
        // 如果当前 token 不是操作符，则将其转化为整数并压入栈中
        if (!(strcmp(token, "+") == 0 || strcmp(token, "-") == 0 ||
              strcmp(token, "*") == 0 || strcmp(token, "/") == 0)) {
            stack[top++] = atoi(token);
        } else {
            // 弹出两个数字进行运算
            int num2 = stack[--top];
            int num1 = stack[--top];
            int last;
            // 根据操作符执行相应的数学运算，并将结果重新压入栈中
            if (token[0] == '+') last = num1 + num2;
            else if (token[0] == '-') last = num1 - num2;
            else if (token[0] == '*') last = num1 * num2;
            else last = num1 / num2; // C 整数除法即向零截断，等价于 int(num1/num2)
            stack[top++] = last;
        }
    }
    int ans = stack[0];
    free(stack);
    // 最后栈中仅剩一个元素即为计算结果
    return ans;
}
