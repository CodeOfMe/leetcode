// 908. Smallest Range I
#include "common.h"

int smallestRangeI(int* A, int ASize, int K) {
    int mn = A[0], mx = A[0];
    for (int i = 1; i < ASize; i++) {
        if (A[i] < mn) mn = A[i];
        if (A[i] > mx) mx = A[i];
    }
    int l = mn + K;   // 最小值加上 K
    int r = mx - K;   // 最大值减去 K
    return l >= r ? 0 : r - l;  // 能重合返回 0，否则返回差值
}
