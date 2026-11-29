// 978. Longest Turbulent Subarray
#include "common.h"

// 先用相邻比较得到趋势数组 arr（1 升序，0 降序），再统计趋势交替的最长子数组
int maxTurbulenceSize(int* A, int ASize) {
    if (ASize == 0) return 0;
    // arr[i] 表示 A[i] < A[i+1]，长度 ASize-1
    int* arr = (int*)malloc(sizeof(int) * (ASize > 1 ? ASize - 1 : 1));
    for (int i = 1; i < ASize; i++) arr[i - 1] = (A[i - 1] < A[i]) ? 1 : 0;

    // 长度不足 2 时结果是 ASize，否则初始为 2（与 Python 的 1 + (len>1) 对齐）
    int cur = 1 + (ASize > 1);
    int mx = cur;
    for (int i = 1; i < ASize - 1; i++) {
        // 相邻元素不等且趋势发生翻转，湍流长度 +1
        if (A[i] != A[i + 1] && arr[i] != arr[i - 1]) {
            cur += 1;
            if (cur > mx) mx = cur;
        } else {
            cur = 2;
        }
    }
    free(arr);
    return mx;
}
