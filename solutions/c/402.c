// 402. Remove K Digits
#include "common.h"

// 单调栈：从左到右扫描，若还能删(k>0)且栈顶比当前数字大就弹出栈顶，
// 保证结果尽量小。最后若还有剩余 k 则从末尾删掉，再去前导零，空则返回 "0"。
char* removeKdigits(char* num, int k) {
    int n = (int)strlen(num);
    char* out = (char*)malloc(n + 1);
    int top = 0;
    for (int i = 0; i < n; i++) {
        char digit = num[i];
        while (k > 0 && top > 0 && out[top - 1] > digit) {
            top--;
            k--;
        }
        out[top++] = digit;
    }
    // 若还有剩余 k，从末尾删掉（k 可能大于 top，取 min）
    if (k > 0) {
        top -= k;
        if (top < 0) top = 0;
    }
    // 去前导零
    int start = 0;
    while (start < top && out[start] == '0') start++;
    int len = top - start;
    char* res = (char*)malloc(len + 1);
    if (len == 0) {
        res[0] = '0';
        res[1] = '\0';
    } else {
        memcpy(res, out + start, len);
        res[len] = '\0';
    }
    free(out);
    return res;
}
