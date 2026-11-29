// 1089. Duplicate Zeros
#include "common.h"

// 直接在原数组上操作，不返回任何值。遍历数组并处理 0 元素的复制逻辑。
// 忠实还原 Python：先复制原数组副本，再按副本写入 arr。
void duplicateZeros(int* arr, int arrSize) {
    int* copy = (int*)malloc(sizeof(int) * arrSize);
    for (int k = 0; k < arrSize; k++) copy[k] = arr[k];

    int i = 0;
    for (int k = 0; k < arrSize; k++) {
        if (i >= arrSize) break;
        int num = copy[k];
        arr[i] = num;
        if (num == 0) {
            i += 1;
            if (i < arrSize) arr[i] = num;
        }
        i += 1;
    }
    free(copy);
}
