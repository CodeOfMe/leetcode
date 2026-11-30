// 942. DI String Match
#include "common.h"

int* diStringMatch(char* S, int* returnSize) {
    int n = (int)strlen(S);
    int* arr = (int*)malloc(sizeof(int) * (size_t)(n + 1));
    int l = 0, r = n, sz = 0;
    for (int i = 0; i < n; i++) {
        if (S[i] == 'I') { arr[sz++] = l++; }   // 'I' 取当前最小
        else { arr[sz++] = r--; }               // 'D' 取当前最大
    }
    arr[sz++] = l;                               // 最后一个数字
    *returnSize = sz;
    return arr;
}
