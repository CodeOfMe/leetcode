// 1209. Remove All Adjacent Duplicates in String II
#include "common.h"

// 栈记录 (字符, 连续次数)；达到 k 次则弹出
char* removeDuplicates(char* s, int k) {
    int n = strlen(s);
    char* stc = (char*)malloc(n);     // 栈：字符
    int* stn = (int*)malloc(n);       // 栈：计数
    int top = 0;

    for (int idx = 0; idx < n; idx++) {
        char c = s[idx];
        if (top == 0 || stc[top - 1] != c) {
            stc[top] = c; stn[top] = 1; top++;
        } else {
            stn[top - 1]++;
        }
        if (top > 0 && stn[top - 1] == k) top--; // 达到 k 次，弹出
    }

    char* res = (char*)malloc(top + 1);
    int pos = 0;
    for (int i = 0; i < top; i++)
        for (int j = 0; j < stn[i]; j++)
            res[pos++] = stc[i];
    res[pos] = 0;
    free(stc); free(stn);
    return res;
}
