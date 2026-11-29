// 682. Baseball Game
#include "common.h"

// 用栈 arr 依次处理数字与 'C'(撤销)、'D'(翻倍)、'+'(前两者之和) 操作，最后求和。
int calPoints(char** ops, int opsSize) {
    int* arr = (int*)malloc(sizeof(int) * opsSize);
    int top = 0, total = 0;
    for (int i = 0; i < opsSize; i++) {
        char* op = ops[i];
        char c0 = op[0];
        if (c0 >= '0' && c0 <= '9') {           // 正数
            arr[top++] = atoi(op);
        } else if (c0 == '-' && op[1]) {        // 负数
            arr[top++] = atoi(op);
        } else if (c0 == 'C' && top > 0) {      // 撤销上一个
            top--;
        } else if (c0 == 'D' && top > 0) {      // 上一个翻倍
            arr[top] = arr[top - 1] * 2; top++;
        } else if (top >= 2) {                  // '+'：上两个之和
            arr[top] = arr[top - 1] + arr[top - 2]; top++;
        }
    }
    for (int i = 0; i < top; i++) total += arr[i];
    free(arr);
    return total;
}
