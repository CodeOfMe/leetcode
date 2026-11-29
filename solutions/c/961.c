// 961. N-Repeated Element in Size 2N Array
#include "common.h"

int repeatedNTimes(int* A, int ASize) {
    // 题目保证有且仅有一个元素重复出现，返回第一个重复出现的即可
    for (int i = 0; i < ASize; i++)
        for (int j = i + 1; j < ASize; j++)
            if (A[i] == A[j]) return A[i];
    return A[0];
}
