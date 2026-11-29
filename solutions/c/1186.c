// 1186. Maximum Subarray Sum with One Deletion
#include "common.h"

// 计算最大子数组和（允许删除一个元素）
// 思路：用前缀/后缀的最大子数组和（Kadane 变体），枚举被删除的位置
int maximumSum(int* arr, int arrSize) {
    int n = arrSize;
    int *lSum = (int*)malloc(sizeof(int) * n); // 以 i 结尾的最大子数组和
    int *rSum = (int*)malloc(sizeof(int) * n); // 以 i 开头的最大子数组和

    // 正向累积：sm - mn 即以 i 结尾的最大子数组和
    int sm = 0, mn = 0;
    for (int i = 0; i < n; i++) {
        sm += arr[i];
        lSum[i] = sm - mn;
        if (sm < mn) mn = sm;
    }
    // 逆向累积：以 i 开头的最大子数组和
    sm = 0; mn = 0;
    for (int i = n - 1; i >= 0; i--) {
        sm += arr[i];
        rSum[i] = sm - mn;
        if (sm < mn) mn = sm;
    }

    int res = INT_MIN;
    int mx = INT_MIN;
    bool hasNonNeg = false;
    for (int i = 0; i < n; i++) {
        int cur;
        if (arr[i] >= 0)
            cur = lSum[i] + rSum[i] - arr[i];      // 不删除，包含 i
        else
            cur = lSum[i] + rSum[i] - 2 * arr[i];  // 删除 i
        if (cur > res) res = cur;
        if (arr[i] >= 0) hasNonNeg = true;
        if (arr[i] > mx) mx = arr[i];
    }
    free(lSum);
    free(rSum);
    // 有非负数则返回带删除的最大和，否则只能保留单个最大值
    return hasNonNeg ? res : mx;
}
