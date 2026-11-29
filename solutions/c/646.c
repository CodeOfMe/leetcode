// 646. Maximum Length of Pair Chain
#include "common.h"

static int cmpSecond(const void* a, const void* b) {
    const int* pa = *(const int**)a;
    const int* pb = *(const int**)b;
    return pa[1] - pb[1];
}

// 按每对第二个值排序后贪心：前驱的右值 < 当前左值即可延长链路
int findLongestChain(int** pairs, int pairsSize, int* pairsColSize) {
    qsort(pairs, pairsSize, sizeof(int*), cmpSecond);
    int res = 1, pre = pairs[0][1];
    for (int i = 1; i < pairsSize; i++) {
        if (pre < pairs[i][0]) {
            pre = pairs[i][1];
            res++;
        }
    }
    return res;
}
