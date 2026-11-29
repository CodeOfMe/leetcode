// 537. Complex Number Multiplication
#include "common.h"

// 解析形如 "2+3i" 的复数字符串：实部、'+'、虚部(可带负号)，末尾 'i'。
// 与 Python 的 a[:-1].split("+") 等价，但不修改输入串（避免写只读字面量）。
static void parse(const char* s, int* re, int* im) {
    int r, i;
    sscanf(s, "%d+%d", &r, &i);   // "%d+%d" 自然匹配实部、加号、虚部（含负号），忽略末尾 i
    *re = r;
    *im = i;
}

char* complexNumberMultiply(char* num1, char* num2) {
    int ra, ia, rb, ib;
    parse(num1, &ra, &ia);
    parse(num2, &rb, &ib);
    int real = ra * rb - ia * ib;
    int imag = ra * ib + rb * ia;
    // "real+imagi"，估算缓冲长度
    char* res = (char*)malloc(64);
    sprintf(res, "%d+%di", real, imag);
    return res;
}
