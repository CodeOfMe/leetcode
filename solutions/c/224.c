// 224. Basic Calculator
#include "common.h"

// 用栈保存中间结果与操作符，忠实还原 Python 的栈式算法。
// 栈里既存数字也存操作符：操作符存其字符码，数字存其值。
int calculate(char* s) {
    int n = (int)strlen(s);
    int* val = (int*)malloc(sizeof(int) * (n + 1));
    int top = 0;
    int i = 0, num = 0;

    while (i < n) {
        int j = i;
        // 将连续的数字转换为整数并记录位置
        while (j < n && isdigit((unsigned char)s[j])) {
            num = num * 10 + (s[j] - '0');
            j++;
        }

        if (i != j) {
            // 解析了一个数字：若栈非空且前一个字符不是 '('，
            // 则与栈顶的操作符、左操作数合并
            if (top > 0 && s[i - 1] != '(') {
                int op = val[top - 1]; top--;   // 弹出操作符
                int n1 = val[top - 1]; top--;   // 弹出左操作数
                int res = (op == '+') ? (n1 + num) : (n1 - num);
                val[top++] = res;
            } else {
                val[top++] = num;
            }
            num = 0;
            j = j - 1;
        } else if (s[i] == '+' || s[i] == '-') {
            // 遇到加减号，直接压入栈中
            val[top++] = s[i];
        } else if (s[i] == ')' && top > 1) {
            // 遇到右括号：弹出 右操作数 / 操作符 / 左操作数 进行计算
            int n2 = val[top - 1]; top--;
            int op = val[top - 1]; top--;
            int n1 = val[top - 1]; top--;
            int res = (op == '+') ? (n1 + n2) : (n1 - n2);
            val[top++] = res;
        }

        i = j + 1;
    }

    int ans = val[top - 1];   // 最终结果在栈顶
    free(val);
    return ans;
}
