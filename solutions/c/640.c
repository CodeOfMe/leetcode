// 640. Solve the Equation
#include "common.h"

// 计算表达式 s[lo,hi) 中 x 的系数与常数项
static void calc(char* s, int lo, int hi, int* pX, int* pNum) {
    int smX = 0, smNum = 0;
    int add = 1;          // 当前项的符号，1 为正
    int num = 0, hasNum = 0;  // 当前累积数字及其是否存在
    for (int i = lo; i <= hi; i++) {
        char c = (i < hi) ? s[i] : '+';   // 末尾补一个 '+' 触发收尾
        if (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            hasNum = 1;
        } else if (c == 'x') {
            if (hasNum) smX += add ? num : -num;
            else smX += add ? 1 : -1;
            num = 0; hasNum = 0;
        } else { // '+' 或 '-'
            if (hasNum) smNum += add ? num : -num;
            num = 0; hasNum = 0;
            add = (c == '+');
        }
    }
    *pX = smX; *pNum = smNum;
}

char* solveEquation(char* equation) {
    int n = (int)strlen(equation);
    int eqpos = (int)(strchr(equation, '=') - equation);
    int lX, lNum, rX, rNum;
    calc(equation, 0, eqpos, &lX, &lNum);
    calc(equation, eqpos + 1, n, &rX, &rNum);

    char* res = (char*)malloc(64);
    if (lX == rX) {
        strcpy(res, lNum != rNum ? "No solution" : "Infinite solutions");
    } else {
        // 方程保证整除，C 的整除截断与 Python floor 结果一致
        int x = (lNum - rNum) / (rX - lX);
        sprintf(res, "x=%d", x);
    }
    return res;
}
