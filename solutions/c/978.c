// 978. Longest Turbulent Subarray
#include "common.h"

int maxTurbulenceSize(int* A, int ASize) {
    if (ASize == 0) return 0;
    // arr[i] 记录 A[i] < A[i+1] 的趋势，长度 ASize-1
    bool arr[ASize > 1 ? ASize - 1 : 1];
    for (int i = 1; i < ASize; i++) arr[i - 1] = A[i - 1] < A[i];
    int cur = 1 + (ASize > 1);
    int mx = cur;
    for (int i = 1; i < ASize - 1; i++) {
        if (A[i] != A[i + 1] && arr[i] != arr[i - 1]) {
            cur += 1;
            if (cur > mx) mx = cur;
        } else {
            cur = 2;
        }
    }
    return mx;
}
