// 1130. Minimum Cost Tree From Leaf Values
#include "common.h"

// 单调栈：栈底放 INT_MAX 哨兵（对应 Python 的 float('inf')）。
// 当栈顶 <= 当前元素 a 时弹出 mid，累加 mid * min(新栈顶, a)。
int mctFromLeafValues(int* A, int ASize) {
    int res = 0;
    int* stack = (int*)malloc(sizeof(int) * (ASize + 1));
    int top = 0;
    stack[top++] = INT_MAX; // 哨兵
    for (int idx = 0; idx < ASize; idx++) {
        int a = A[idx];
        while (stack[top - 1] <= a) {
            int mid = stack[--top];
            int mn = stack[top - 1] < a ? stack[top - 1] : a;
            res += mid * mn;
        }
        stack[top++] = a;
    }
    while (top > 2) {
        res += stack[--top] * stack[top - 1];
    }
    free(stack);
    return res;
}
