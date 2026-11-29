// 989. Add to Array-Form of Integer
#include "common.h"

int* addToArrayForm(int* A, int ASize, int K, int* returnSize) {
    // 从末位开始把 K 逐位加进去
    for (int i = ASize - 1; i >= 0; i--) {
        int t = A[i] + K;
        A[i] = t % 10;
        K = t / 10;
    }
    // 剩余 K 的数字位数
    int extra = 0;
    { int tmp = K; while (tmp > 0) { extra++; tmp /= 10; } }
    if (extra == 0) {
        *returnSize = ASize;
        return A;
    }
    int* res = (int*)malloc(sizeof(int) * (extra + ASize));
    for (int i = extra - 1; i >= 0; i--) { res[i] = K % 10; K /= 10; }
    for (int i = 0; i < ASize; i++) res[extra + i] = A[i];
    *returnSize = extra + ASize;
    return res;
}
