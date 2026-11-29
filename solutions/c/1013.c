// 1013. Partition Array Into Three Parts With Equal Sum
#include "common.h"

bool canThreePartsEqualSum(int* A, int ASize) {
    int total = 0;
    for (int i = 0; i < ASize; i++) total += A[i];
    // Python 用 floor 整除，对负数需注意，这里要求能整除
    if (total % 3 != 0) {
        // Python: tar = sum//3 仍然取整，继续判断 cnt==3；这里保持忠实逻辑
    }
    int tar = total / 3;
    // 处理 Python floor 除：当 total<0 且不能被 3 整除时 floor 比 C 截断少 1
    if (total % 3 != 0 && total < 0) tar -= 1;
    int sm = 0, cnt = 0;
    for (int i = 0; i < ASize; i++) {
        sm += A[i];
        if (sm == tar) {
            sm = 0;
            cnt += 1;
        }
    }
    return cnt == 3;
}
