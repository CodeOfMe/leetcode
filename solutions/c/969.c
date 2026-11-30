// 969. Pancake Sorting
#include "common.h"

// 从大到小依次把当前最大值 x 归位：
// 先翻转到开头（i+1 次），再整体翻转到位置 x；翻转后相当于把 A[i] 移除。
// 忠实还原 Python: A = A[:i:-1] + A[:i]（丢弃下标 i 处的元素）。
int* pancakeSort(int* A, int ASize, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * 2 * ASize);
    int rn = 0;
    int n = ASize;
    for (int x = n; x > 1; x--) {
        int i = 0;
        while (A[i] != x) i++;
        res[rn++] = i + 1;
        res[rn++] = x;
        int* tmp = (int*)malloc(sizeof(int) * n);
        int idx = 0;
        for (int k = n - 1; k > i; k--) tmp[idx++] = A[k]; // A[:i:-1]
        for (int k = 0; k < i; k++) tmp[idx++] = A[k];     // A[:i]
        memcpy(A, tmp, sizeof(int) * idx);
        n = idx;
        free(tmp);
    }
    *returnSize = rn;
    return res;
}
