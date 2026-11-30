// 775. Global and Local Inversions
#include "common.h"

// 理想排列等价于每个元素与自身下标之差不超过 1
bool isIdealPermutation(int* A, int ASize) {
    for (int i = 0; i < ASize; i++) {
        if (!(i - 1 <= A[i] && A[i] <= i + 1)) return false;
    }
    return true;
}
