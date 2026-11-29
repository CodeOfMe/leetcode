// 896. Monotonic Array
#include "common.h"

bool isMonotonic(int* A, int ASize) {
    bool nonDecreasing = true, nonIncreasing = true;
    for (int i = 1; i < ASize; i++) {
        if (A[i] < A[i - 1]) nonDecreasing = false;     // 破坏非递减
        if (A[i] > A[i - 1]) nonIncreasing = false;     // 破坏非递增
    }
    return nonDecreasing || nonIncreasing;
}
