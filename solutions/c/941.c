// 941. Valid Mountain Array
#include "common.h"

bool validMountainArray(int* A, int ASize) {
    // 找最大值索引（等价于 Python 的 A.index(max(A))）
    int i = 0, mx = A[0];
    for (int k = 1; k < ASize; k++) {
        if (A[k] > mx) { mx = A[k]; i = k; }
    }
    // 空/单元素，或最大值在边界，都不是有效山脉
    if (ASize == 0 || !(0 < i && i < ASize - 1)) return false;
    // 前半段严格升序
    for (int k = 0; k < i; k++)
        if (!(A[k] < A[k + 1])) return false;
    // 后半段严格降序
    for (int k = i; k < ASize - 1; k++)
        if (!(A[k] > A[k + 1])) return false;
    return true;
}
